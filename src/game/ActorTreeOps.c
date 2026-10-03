#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/BuildFacingBasisMtx44.h"
#include "game/PsVec.h"
#include "game/UnitAxes.h"
#include "game/Vec3NormalizeH.h"
#include "game/fabsf.h"
#include "game/FlagParentGroup.h"
#include "game/FlagAncestorGroups.h"
#include "game/AllocExtraBuffer.h"
#include "game/PoolNodeList.h"
#include "game/AllocActor.h"
#include "game/AllocActorSlot.h"
#include "game/GetActorType13ExtraDataSize.h"
#include "game/Scene.h"

#include "game/CollisionTree.h"
#include "game/RotateVectors.h"
#include "game/FindSurfacesAboveAndBelow.h"
#include "game/OctreeCollision.h"
#include "game/SceneFltMax.h"
#include "game/PoolNodeReleaseHook.h"
#include "doom/z_zone.h"
#include "game/FreeOctreeRoot.h"
#include "game/SetTaskManagerSlot.h"
#include "game/ActorInitValueSecondHopTargets.h"
#include "game/FreeActorVertexBuffer.h"
#include "game/AnimSkeleton.h"
#include "game/RenderSlotExtraData.h"
#include "game/ActorType8ExtraData.h"
#include "game/AllocShapeVertexBuffer.h"
#include "game/RenderSlotAnim.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/RenderSlotKeyTable.h"
#include "game/InitActorFromTemplate.h"
#include "game/MergeAabbTreeRecursive.h"




   /* still undecompiled; real 2-arg signature confirmed in game/LevelState.c/FrontEndEntry.c */
  
/* raw bulk-copy chunks - see AccumulateRecordOutput/`b`'s own copy
 * in game/AccumulateSweepAgainstFaceRecordList.c for the same "struct assignment produces
 * retail's real load/store pairing" idiom used here. */
typedef struct {
    u32 w[8];
} RawWords8;

/**
 * @note Address: 0x800B08E8
 * @note Size: 0x114
 * @note Match: 100% (fuzzy)
 *
 * Row 2 is the horizontal part of whichever of the actor's second and third
 * basis rows points less up (so it is never nearly vertical), normalised;
 * row 1 is the world up axis; row 0 is row 1 crossed with row 2; row 3 is
 * (0, 0, 0, 1).
 */
void BuildFacingBasisMtx44(Mtx44 dst, Actor *actor) {
    if (fabsf(actor->rot[1].y) > fabsf(actor->rot[2].y)) {
        dst[2][0] = actor->rot[2].x;
        dst[2][1] = 0.0f;
        dst[2][2] = actor->rot[2].z;
        dst[2][3] = 0.0f;
    } else {
        dst[2][0] = actor->rot[1].x;
        dst[2][1] = 0.0f;
        dst[2][2] = actor->rot[1].z;
    }
    NormalizeVec3(dst[2]);
    dst[1][0] = g_unitAxes[1].x;
    dst[1][1] = g_unitAxes[1].y;
    dst[1][2] = g_unitAxes[1].z;
    dst[1][3] = 0.0f;
    dst[3][0] = 0.0f;
    dst[3][1] = 0.0f;
    dst[3][2] = 0.0f;
    dst[3][3] = 1.0f;
    CrossVec((Vec *) dst[1], (Vec *) dst[2], (Vec *) dst[0]);
}

/**
 * @note Address: 0x800B09FC
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * If the parent of `actor` is a group node (tree state 2 or 9), flags it
 * with 0x01000000.
 */
void FlagParentGroup(Actor *actor) {
    Actor *node = actor->parent;

    if (node != NULL) {
        s32 state = node->treeState;
        if (state == 2 || state == 9) {
            node->flags |= 0x01000000;
        }
    }
}

/**
 * @note Address: 0x800B0A2C
 * @note Size: 0x44
 * @note Match: 97.06% (fuzzy)
 *
 * Flags the chain of group nodes (tree state 2 or 9) above `actor` with
 * `mask`, nearest first. It stops at the first ancestor that is not a group
 * node or that already has every bit of `mask`.
 *
 * NonMatching: pure register-allocation tiebreak (retail keeps `node` in r5
 * across the loop and the flags temp in r3, this swaps them) after matching
 * retail's branch senses and unsigned mask compare.
 */
void FlagAncestorGroups(Actor *actor, u32 mask) {
    Actor *node = actor->parent;

    while (node != NULL) {
        s32 state = node->treeState;

        if (state != 2) {
            if (state != 9) {
                return;
            }
        }

        {
            u32 flags = node->flags;

            if ((flags & mask) == mask) {
                return;
            }

            node->flags = flags | mask;
        }

        node = node->parent;
    }
}

/* Walks over a collision node, its descendants (child/next links) and, if
 * withSiblings, its following siblings. MWCC inlines each walk into itself
 * three levels deep. */

/**
 * @note Address: 0x800B0A70
 * @note Size: 0x314
 */
void ClearCollisionTreeFlags(Actor *node, u32 flags, BOOL withSiblings) {
    node->flags &= ~flags;
    if (node->child != NULL) {
        ClearCollisionTreeFlags(node->child, flags, TRUE);
    }
    if (withSiblings && node->next != NULL) {
        ClearCollisionTreeFlags(node->next, flags, TRUE);
    }
}

/**
 * @note Address: 0x800B0D84
 * @note Size: 0x310
 */
void SetCollisionTreeFlags(Actor *node, u32 flags, BOOL withSiblings) {
    node->flags |= flags;
    if (node->child != NULL) {
        SetCollisionTreeFlags(node->child, flags, TRUE);
    }
    if (withSiblings && node->next != NULL) {
        SetCollisionTreeFlags(node->next, flags, TRUE);
    }
}

/**
 * @note Address: 0x800B1094
 * @note Size: 0x4F4
 *
 * Rotates each node's basis by `rot` and marks it rotated. Does not
 * descend below nodes in tree state 9.
 */
void RotateCollisionTree(Actor *node, Mtx rot, BOOL withSiblings) {
    RotateVectors(rot, &node->basisRow0, &node->basisRow0, 3);
    node->flags |= ACTOR_FLAG_ROTATED;
    if (node->treeState != 9 && node->child != NULL) {
        RotateCollisionTree(node->child, rot, TRUE);
    }
    if (withSiblings && node->next != NULL) {
        RotateCollisionTree(node->next, rot, TRUE);
    }
}

/**
 * @note Address: 0x800B1588
 * @note Size: 0x450
 *
 * Moves each node's position by `offset`. Does not descend below nodes in
 * tree state 9.
 */
void TranslateCollisionTree(Actor *node, Vec *offset, BOOL withSiblings) {
    AddVecInPlace(&node->pos, offset);
    if (node->treeState != 9 && node->child != NULL) {
        TranslateCollisionTree(node->child, offset, TRUE);
    }
    if (withSiblings && node->next != NULL) {
        TranslateCollisionTree(node->next, offset, TRUE);
    }
}

/**
 * @note Address: 0x800B19FC
 * @note Size: 0x13C
 * @note Match: 100% (fuzzy)
 *
 * The actor system's generic allocator (see game/ActorSpawnQueue.c for
 * the same g_scene "scene" global - this pulls from its
 * +0x48 pool via AllocActorSlot). `type` selects a jump table entry
 * (jumptable_8024FD40, its own claimed range in this file's splits.txt
 * entry - physically split out of game/sweep_data/sweep_data_8024B138.c,
 * 11 slots for type values 3-13; anything outside that range returns
 * NULL immediately) that decides a per-type "extra data" size to attach
 * via AllocExtraBuffer: 0 for most types, a fixed 0x120 for type 8, a
 * dynamic value from GetActorType13ExtraDataSize() (always 0x84 in this build) for type
 * 13, or an outright NULL return for types 7/9/11/12 (valid range, but
 * explicitly rejected). After allocating the base actor and setting its
 * type (+0x16) and `param2` (+0x14), always ORs flag bit 0x40 into
 * +0x10 and calls LinkPoolNode(initData, actor) - this is the same
 * intrusive-pool-list link primitive used by game/PoolNodeList.c/
 * InitActorFromTemplate.c, here treating `initData` as an optional
 * "owner" node - passed through unless it's the sentinel -1 or a plain
 * NULL, in which case NULL is passed instead. Types 5/6 additionally
 * default 3 floats (+0x68/+0x6C/+0x70) to 0.0f and OR in flag
 * bit 0x80000000; type 8 just clears a byte at +0x17; every other
 * reachable type leaves the pool allocation's own zeroed/prior contents
 * untouched past that point. Called from game/CreateFadeTask.c
 * (type 5), game/AllocRenderSlotEntry.c (type 8), and
 * game/sweep/sweep_800299D0.c (type from caller).
 */
Actor *AllocActor(s32 type, u32 initData, s32 param2) {
    Actor *actor;
    u32 extraSize = 0;

    switch (type) {
    case 3:
    case 4:
    case 5:
    case 6:
    case 10:
        break;
    case 8:
        extraSize = 0x120;
        break;
    case 13:
        extraSize = GetActorType13ExtraDataSize();
        break;
    case 7:
    case 9:
    case 11:
    case 12:
    default:
        return NULL;
    }

    actor = AllocActorSlot(g_scene->actorPool);
    if (actor != NULL) {
        actor->type = (u8) type;
        actor->param2 = (u16) param2;

        if (extraSize != 0) {
            void *extra = AllocExtraBuffer(actor, extraSize, 0);
            if (extra != NULL) {
                *(s32 *) extra = 0;
            }
        }

        actor->flags |= 0x40;

        if (initData != -1 && initData != 0) {
            LinkPoolNode((void *) initData, actor);
        } else {
            LinkPoolNode(NULL, actor);
        }

        if (type == 8) {
            actor->subtype = 0;
        } else if (type == 5 || type == 6) {
            f32 scale = 0.0f;
            actor->scale.x = scale;
            actor->scale.y = scale;
            actor->scale.z = scale;
            actor->flags |= 0x80000000;
            actor->subtype = 0;
        }
    }

    return actor;
}

/**
 * @note Address: 0x800B1B38
 * @note Size: 0x120
 * @note Match: 100.00% (fuzzy)
 *
 * Ground-snap step run as the last part of "finalize a freshly spawned
 * actor" (called by game/WorldHubStateInit.c, game/LevelStateAttractMode.c,
 * game/LevelStateStrokePlay.c, game/SpawnCharacterActor.c, always right
 * after the actor's own position/scale fields are set up) - picks a
 * candidate ground Y for `entity` from up to 2 independent height sources
 * and, if it clears a sentinel floor, writes it into `entity`'s own
 * position Y (`entity+0x3c`).
 *
 * Source 1: `g_scene->field0x1C` (a collision/ground-probe context,
 * see that field's own struct comment) is queried via
 * `FindNearestNodeAndStoreResult(ctx, entity+0x38, &candidate)` using the
 * actor's own XYZ position as the query point. On failure (no context, or
 * the search itself reports nothing found), `candidate` instead starts at
 * the `-3.4028235e+38f` sentinel.
 *
 * Source 2: `FindSurfacesAboveAndBelow`, a separate floor/ceiling collision-node
 * classification search, run against the SAME query point through a
 * GroundProbe. Its low 2 return bits select how `candidate` gets refined:
 * bit 0 means a floor (`probe.floorY`) was found, bit 1 means a ceiling
 * (`probe.ceilY`) was found.
 * - floor only: `candidate` raised to the floor height if higher.
 * - ceiling only: `candidate` replaced by the ceiling height if
 *   `candidate` is still exactly the `-3.4028235e+38f` sentinel, or if the
 *   ceiling is lower than `candidate`.
 * - both: `candidate` raised to the floor height if higher, THEN clamped
 *   down to the ceiling height if the ceiling is lower - i.e. squeezed
 *   into the found floor/ceiling gap.
 * - neither: `candidate` is left exactly as source 1 produced it.
 *
 * Finally, if `candidate` clears the `-3.4028235e+38f` sentinel, it's written
 * into `entity+0x3c` (position Y); otherwise the actor's existing Y (0,
 * already zeroed by every known caller before this call) is left alone.
 * Always returns TRUE - every known caller discards the result.
 */
BOOL SnapActorToGroundHeight(void *entity) {
    u8 *e = (u8 *) entity;
    void *ctx = g_scene->field0x1C;
    f32 candidate;
    GroundProbe probe;
    s32 bits;

    if (ctx == NULL || FindNearestNodeAndStoreResult(ctx, e + 0x38, &candidate) == 0) {
        candidate = -3.4028235e+38f;
    }

    probe.pos = *(Vec *) (e + 0x38);

    bits = FindSurfacesAboveAndBelow(&probe) & 3;

    switch (bits) {
    case 0:
        break;
    case 1: {
        f32 floorY = probe.floorY;
        if (floorY > candidate) {
            candidate = floorY;
        }
        break;
    }
    case 2:
        if (-3.4028235e+38f == candidate || probe.ceilY < candidate) {
            candidate = probe.ceilY;
        }
        break;
    case 3: {
        f32 floorY = probe.floorY;
        if (floorY > candidate) {
            candidate = floorY;
        }
        {
            f32 ceilY = probe.ceilY;
            if (ceilY < candidate) {
                candidate = ceilY;
            }
        }
        break;
    }
    default:
        break;
    }

    if (candidate > -3.4028235e+38f) {
        *(f32 *) (e + 0x3c) = candidate;
    }

    return TRUE;
}

/**
 * @note Address: 0x800B1C58
 * @note Size: 0x130
 * @note Match: 96.05% (fuzzy)
 * (jump table now resolves to the real named `jumptable_8024FD6C` via
 * this file's own claimed splits.txt range - see
 * kero_switch_jumptable_ceiling_is_fixable memory - leaving only the
 * register tie-break below)
 *
 * The shared pool-node release hook: registered via
 * game/InitScene.c's `SetPoolNodeReleaseHook((s32) PoolNodeReleaseHook)`,
 * and invoked as `g_poolNodeReleaseHook(n)` from
 * game/ReleasePoolNode.c's own `ReleasePoolNode` right before it
 * frees `n`'s own generic +0x74 extra-data buffer - confirming the real
 * signature takes the released node itself (NOT `void(void)`, the stale
 * placeholder this file's header previously declared). Switches on the
 * node's own +0x16 "actor type" byte (the SAME byte
 * game/ReleaseActorPoolNode.c and game/ReleasePoolNode.c's own
 * ReleasePoolNode already inspect) via a real
 * jumptable_8024FD6C-dispatching `switch` (same proven pattern as
 * game/ActorTree.c's own jumptable_8024FD40 switch - MWCC's own
 * compiler-synthesized table, not a hand-claimed one; sweep_data's
 * already-landed `jumptable_8024FD6C` array, expressed as
 * `PoolNodeReleaseHook + offset` entries, is independent confirmation of every
 * case target address used here) to run per-actor-kind teardown of
 * whatever sub-resources that kind owns, before the generic +0x74 free:
 *  - type 3 or 0xC: if flag bit 0x04000000 of +0x10 is set, frees (and
 *    clears) +0x74's own +0xC sub-buffer.
 *  - type 4: if the slot's model has a second skeleton's data, frees it
 *    and tears that skeleton down via FreeAnimSkeleton, then always
 *    calls FreeActorVertexBuffer(node) (already-landed: clears +0x74's own +0xD0
 *    and frees its +0xDC if set).
 *  - type 5 or 6: 4 consecutive Task* slots at +0x68/+0x6C/+0x70/+0x74
 *    are each freed via FreeTaskFromPool and cleared if non-NULL (the
 *    SAME task-pool release FreeTaskFromPool's own comment already
 *    names this exact call site as its "sole bl caller").
 *  - type 7: frees +0x74 via FreeOctreeRoot (the render-
 *    slot weight-blend struct's own real teardown helper) and clears
 *    +0x74.
 *  - type 8: if +0x74's own +4 byte is 0x12 or 0x13, frees (but does
 *    NOT clear) +0x74's own +0x1C sub-buffer.
 *  - type 9/10/11: no-op (a real jump-table entry pointing at the plain
 *    epilogue, not merged into the out-of-range default path).
 *  - type 0xD: forwards to ForwardOffsetToThunk800CD5B4(node) (already-landed;
 *    forwards again to the still-undecompiled ForwardToSndRemoveEmitter).
 *  - anything else (a bounds check on `(type - 3) > 10` unsigned, before
 *    the jump table is even indexed): no-op.
 * `node` is a real `Actor*` (game/Actor.h); type-4's own +0xD0 sub-buffer
 * is the confirmed `RenderSlotExtraData.link` field (game/
 * RenderSlotExtraData.h). Other real struct/field names largely
 * unconfirmed past what's documented above and in the sibling
 * pool-node-release files.
 *
 * NonMatching (19 real diffs, raw_bytes_match, down from 21 once the
 * jump table's own relocation name resolved - see above): every case
 * body's own instructions, operand order, and call sequence already
 * match byte-for-byte - the whole remaining residual is:
 * A genuine r29/r30 register tie-break: retail keeps `node` itself in
 *    r30 and the type-5/6 loop counter in r29; this compile picks the
 *    opposite assignment, which by itself accounts for every other
 *    diffed instruction (identical bytes, only the register field
 *    differs). Tried: hoisting the loop counter to function scope,
 *    `int` vs `s32`, reordering the `for` update clause, a separate
 *    pointer local vs. mutating `node` in place, and an array-indexed
 *    rewrite of the type-5/6 loop - none changed the allocation.
 *    decomp-permuter (single-function base.c, ~18,000 iterations,
 *    20 threads, genetic mode): no byte-exact candidate found; the one
 *    "better-scoring" candidate it produced used `p` before assigning
 *    it (real UB, not a legitimate fix) - rejected.
 */
void PoolNodeReleaseHook(u8 *node) {
    Actor *actor = (Actor *) node;

    switch (actor->type) {
    case 3:
    case 0xC:
        if (actor->flags & 0x04000000) {
            if (*(void **) ((u8 *) actor->extraData + 0xC) != NULL) {
                Z_Free(*(void **) ((u8 *) actor->extraData + 0xC));
                *(void **) ((u8 *) actor->extraData + 0xC) = NULL;
            }
        }
        break;
    case 4: {
        RenderSlotExtraData *extraData = (RenderSlotExtraData *) actor->extraData;
        ParsedBlobHeader *model = extraData->link;

        if (model->skeletonData[1] != NULL) {
            Z_Free(model->skeletonData[1]);
            FreeAnimSkeleton(&model->skeletons[1]);
        }
        FreeActorVertexBuffer(node);
        break;
    }
    case 7:
        FreeOctreeRoot(actor->extraData);
        actor->extraData = NULL;
        break;
    case 0xD:
        ForwardOffsetToThunk800CD5B4(actor);
        break;
    case 5:
    case 6: {
        s32 i;

        for (i = 0; i < 4; i++, node += 4) {
            if (*(void **) (node + 0x68) != NULL) {
                FreeTaskFromPool(*(void **) (node + 0x68));
                *(void **) (node + 0x68) = NULL;
            }
        }
        break;
    }
    case 8: {
        ActorType8ExtraData *sub = (ActorType8ExtraData *) actor->extraData;
        u32 kind = sub->kind;

        if (kind == 0x12 || kind == 0x13) {
            if (sub->subBuffer != NULL) {
                Z_Free(sub->subBuffer);
            }
        }
        break;
    }
    }
}

/**
 * @note Address: 0x800B1D88
 * @note Size: 0xB8
 * @note Match: 100% (fuzzy)
 *
 * Initializes `ctx`'s own +0x14/+0x16 fields, registers it via
 * LinkPoolNode(g_scene->poolNodeListHead, ctx), then allocates a
 * RenderSlotExtraData (game/RenderSlotExtraData.h) via AllocExtraBuffer(ctx,
 * 0x180, 0) and fills in its 5 confirmed fields: a default scale
 * (1.0f, cached in a local so retail's single load is
 * reused for both scale/scaleMirror), a sentinel (-1), the `link` argument, 2
 * fields copied from `link`'s own +0x58/+0x5A, and (only if `link` is
 * non-NULL) the vertex buffer from AllocShapeVertexBuffer(link). Finishes with
 * SwitchAnimChannel(ctx, 0).
 */
void InitActorFromTemplate(Actor *ctx, ParsedBlobHeader *link) {
    RenderSlotExtraData *extraData;
    f32 scale;

    *(s16 *) ((u8 *) ctx + 0x14) = 0;
    *(s8 *) ((u8 *) ctx + 0x16) = 4;
    LinkPoolNode(g_scene->poolNodeListHead, ctx);

    extraData = (RenderSlotExtraData *) AllocExtraBuffer(ctx, 0x180, 0);
    scale = 1.0f;
    extraData->scale = scale;
    extraData->pendingAnim = -1;
    extraData->animSpeed = scale;
    extraData->link = link;
    extraData->unkE0 = link->firstTexIndex;
    extraData->unkE2 = link->firstTexBindingIndex;
    if (link != NULL) {
        extraData->vertexBuffer = AllocShapeVertexBuffer(link);
    }
    SwitchAnimChannel(ctx, 0);
}

/**
 * @note Address: 0x800B1E40
 * @note Size: 0x218
 * @note Match: 100% (fuzzy)
 *
 * Allocates a render-slot actor identified by `key`. Fast path:
 * LookupRenderSlotKeyRecordFast(mgr->0x60, key, &vecA, &vecB) looks up a live entry; if
 * found, a second lookup LookupRenderSlotKeyRecordSlow(mgr->0x60, key, link+0x50)
 * overwrites `link`'s own +0x10..+0x2c (8 words) from its returned
 * record. Slow path (fast path returned NULL): loads a resource blob
 * via LoadDvdAssetEntry(a, &size), treats it as an offset table
 * (blob+0/+4/+8/+0xc) to carve out 2 sub-ranges, feeding the first to
 * InsertRenderSlotKeyRecordFast(mgr->0x60, key, blob+blob[1], blob[2]-blob[1], &vecA,
 * &vecB) for `link` itself and the second to InsertRenderSlotKeyRecordSlow(mgr->0x60,
 * key, blob+blob[2], blob[3]-blob[2], link+0x50) for the same
 * +0x10..+0x2c overwrite, freeing the blob afterward either way.
 * Allocates the actor via AllocActorSlot(mgr->0x48), fills its own
 * vecAX/Y/Z/vecBX/Y/Z from vecA/vecB, sets param2=0/type=4, and links
 * it into the manager's pool via LinkPoolNode(mgr->0x10, actor).
 * Finally sets up its extra-data buffer (AllocExtraBuffer(actor,
 * 0x180, 0) - the real RenderSlotExtraData struct, game/
 * RenderSlotExtraData.h): scale from 1.0f
 * (mirrored into both its own fields), sentinel -1, `link` stored
 * directly, `link`'s own +0x58/+0x5a copied into 2 fields (read
 * unconditionally, even when `link` is NULL), AllocShapeVertexBuffer(link) if
 * `link` is non-NULL, finishing with SwitchAnimChannel(actor, 0).
 */
Actor *AllocActorFromKey(char **msfPath, char *key) {
    Scene *mgr = g_scene;
    void *link;
    Actor *actor;
    RenderSlotExtraData *extraData;
    RawWords3 vecA;
    RawWords3 vecB;

    link = LookupRenderSlotKeyRecordFast(mgr->renderSlotLookupTable, key, &vecA, &vecB);
    if (link != NULL) {
        AnimSkeleton *rec = LookupRenderSlotKeyRecordSlow(mgr->renderSlotLookupTable, key, (u32 *) ((u8 *) link + 0x50));
        *(RawWords8 *) ((u8 *) link + 0x10) = *(RawWords8 *) rec;
    } else {
        s32 size;
        u8 *blob = (u8 *) LoadDvdAssetEntry(msfPath, &size);

        if (blob != NULL) {
            s32 off1 = *(s32 *) (blob + 4);
            s32 off2 = *(s32 *) (blob + 8);

            link = InsertRenderSlotKeyRecordFast(mgr->renderSlotLookupTable, key, blob + off1, off2 - off1, &vecA, &vecB);
            if (link != NULL) {
                s32 off2b = *(s32 *) (blob + 8);
                s32 off3 = *(s32 *) (blob + 0xc);
                AnimSkeleton *rec = InsertRenderSlotKeyRecordSlow(mgr->renderSlotLookupTable, key, blob + off2b, off3 - off2b, (u32 *) ((u8 *) link + 0x50));
                *(RawWords8 *) ((u8 *) link + 0x10) = *(RawWords8 *) rec;
            }

            Z_Free(blob);
        }
    }

    actor = AllocActorSlot(mgr->actorPool);
    *(RawWords3 *) &actor->vecA.x = vecA;
    *(RawWords3 *) &actor->vecB.x = vecB;
    actor->param2 = 0;
    actor->type = 4;

    LinkPoolNode(g_scene->poolNodeListHead, actor);

    extraData = (RenderSlotExtraData *) AllocExtraBuffer(actor, 0x180, 0);
    {
        f32 scale = 1.0f;
        extraData->scale = scale;
        extraData->pendingAnim = -1;
        extraData->animSpeed = scale;
    }
    extraData->link = link;
    extraData->unkE0 = *(u16 *) ((u8 *) link + 0x58);
    extraData->unkE2 = *(u16 *) ((u8 *) link + 0x5a);
    if (link != NULL) {
        extraData->vertexBuffer = AllocShapeVertexBuffer(link);
    }
    SwitchAnimChannel(actor, 0);

    return actor;
}

/**
 * @note Address: 0x800B2058
 * @note Size: 0x15C
 *
 * Recomputes the bounds of every node in the actor pool `pool` (the node
 * count at +8, the 0x80-byte nodes from +0x10, the shape table at +0).
 * A shape node (treeState 3) takes its shape's box; one flagged 0x10 with
 * shape kind 0 also becomes treeState 11 and drops flags 0x800100. A
 * branch (treeState 2) starts empty, then every root branch with a child
 * is merged up from its subtree (MergeAabbTreeRecursive).
 *
 * NonMatching: register numbering only (the node pointer and its flags
 * swap r5/r7).
 */
void RecomputePoolBounds(void *pool) {
    u8 *base = pool;
    Actor *node;
    s32 i;

    node = (Actor *) (base + 0x10);
    for (i = 0; i < *(s32 *) (base + 8); i++, node = (Actor *) ((u8 *) node + 0x80)) {
        switch (node->treeState) {
        case 3: {
            u32 flags = node->flags;
            ShapeRecord *shape = (*(ShapeTable **) base)->entries[node->shapeIndex].shape;

            if (flags & 0x10) {
                switch (flags & 3) {
                case 0:
                    node->treeState = 0xB;
                    node->flags &= ~0x800100;
                    break;
                }
            }
            node->extentMin.x = shape->min.x;
            node->extentMin.y = shape->min.y;
            node->extentMin.z = shape->min.z;
            node->extentMax.x = shape->max.x;
            node->extentMax.y = shape->max.y;
            node->extentMax.z = shape->max.z;
            break;
        }
        case 2: {
            f32 emptyMin = 3.4028235e+38f;
            f32 emptyMax = -3.4028235e+38f;

            node->extentMin.x = emptyMin;
            node->extentMin.y = emptyMin;
            node->extentMin.z = emptyMin;
            node->extentMax.x = emptyMax;
            node->extentMax.y = emptyMax;
            node->extentMax.z = emptyMax;
            break;
        }
        }
    }

    node = (Actor *) (base + 0x10);
    for (i = 0; i < *(s32 *) (base + 8); i++, node = (Actor *) ((u8 *) node + 0x80)) {
        if (node->treeState == 2 && node->parent == NULL && node->child != NULL) {
            MergeAabbTreeRecursive(node, node->child);
        }
    }
}
