#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/MotionNodeState.h"
#include "game/InvokeOptionalFieldCallback.h"
#include "game/Motion.h"
#include "game/MotionNodeOps.h"
#include "game/SpinMotion.h"
#include "game/UpdateFollowMotion.h"
#include "game/ActorTreeOps.h"
#include "game/PsVec.h"
#include "game/UnitAxes.h"
#include "game/Vec3Math.h"
#include "game/fabsf.h"
#include "game/AllocExtraBuffer.h"
#include "game/PoolNodeList.h"
#include "game/ReleasePoolNode.h"
#include "game/AllocActorSlot.h"
#include "game/GetSfxEmitterExtraDataSize.h"
#include "game/Scene.h"

#include "game/GimmickNatives.h"
#include "game/TransformPoints.h"
#include "game/GroundHeightProbes.h"
#include "game/OctreeCollision.h"
#include "game/DolphinRuntimeState.h"
#include "doom/z_zone.h"
#include "game/Octree.h"
#include "game/SetTaskManagerSlot.h"
#include "game/ActorInitValueSecondHopTargets.h"
#include "game/FreeActorVertexBuffer.h"
#include "game/AnimSkeleton.h"
#include "game/PersistentGameState.h"
#include "game/RenderSlotExtraData.h"
#include "game/AllocShapeVertexBuffer.h"
#include "game/ShapeSkinning.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/RenderSlotKeyTable.h"
#include "game/InsertRenderSlotKeyRecordFast.h"
#include "game/InsertRenderSlotKeyRecordSlow.h"
#include "game/LookupRenderSlotKeyRecordFast.h"
#include "game/LookupRenderSlotKeyRecordSlow.h"
#include "game/ResetRenderSlotLookupTable.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/MergeAabbTreeRecursive.h"
#include "game/ActorPool.h"
#include "game/SetActorPoolShapeTable.h"

   /* still undecompiled; real 2-arg signature confirmed in LevelState/FrontEndEntry.c */
  
/* raw bulk-copy chunks - see AccumulateRecordOutput/`b`'s own copy
 * in AccumulateSweepAgainstFaceRecordList for the same "struct assignment produces
 * retail's real load/store pairing" idiom used here. */
typedef struct {
    u32 w[8];
} RawWords8;

/**
 * @note Address: 0x800B1E40
 * @note Size: 0x218
 * @note Match: 98.51% (fuzzy) 25 (objcmp) 25 (rawdiff)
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
/* The header of an .msf model file: where its model resource and its
 * skeleton data sit in the file. */
typedef struct MsfFile {
    u32 unk00;
    s32 modelOffset;    /* 0x04 */
    s32 skeletonOffset; /* 0x08: also the model's end */
    s32 endOffset;      /* 0x0C: the skeleton's end */
} MsfFile;

/**
 * @note Address: 0x800B2058
 * @note Size: 0x15C
 *
 * Recomputes the bounds of every node in the actor pool `pool` (the node
 * count at +8, the 0x80-byte nodes from +0x10, the shape table at +0).
 * A shape node (type 3) takes its shape's box; one flagged 0x10 with
 * shape kind 0 also becomes type 11 and drops flags 0x800100. A
 * branch (type 2) starts empty, then every root branch with a child
 * is merged up from its subtree (MergeAabbTreeRecursive).
 *
 * NonMatching: register numbering only (the node pointer and its flags
 * swap r5/r7).
 * @note Match: 98.51% (fuzzy) 25 (objcmp) 25 (rawdiff)
 */
void RecomputePoolBounds(void *pool) {
    ActorPool *base = pool;
    Actor *node;
    s32 i;

    node = base->slots;
    for (i = 0; i < base->highWater; i++, node++) {
        switch (node->type) {
        case ACTOR_TYPE_CODED: {
            u32 flags = node->flags;
            ShapeRecord *shape = base->shapeTable->entries[node->shapeIndex].shape;

            if (flags & 0x10) {
                switch (flags & ACTOR_FLAG_SHAPE_KIND_MASK) {
                case 0:
                    node->type = ACTOR_TYPE_BAKED;
                    node->flags &= ~(ACTOR_FLAG_HAS_EVENT | ACTOR_FLAG_STEPPABLE);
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
        case ACTOR_TYPE_BRANCH: {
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

    node = base->slots;
    for (i = 0; i < base->highWater; i++, node++) {
        if (node->type == ACTOR_TYPE_BRANCH && node->parent == NULL && node->child != NULL) {
            MergeAabbTreeRecursive(node, node->child);
        }
    }
}

Actor *AllocActorFromKey(char **msfPath, char *key) {
    Scene *mgr = g_scene;
    ParsedBlobHeader *link;
    Actor *actor;
    RenderSlotExtraData *extraData;
    RawWords3 vecA;
    RawWords3 vecB;

    link = LookupRenderSlotKeyRecordFast(mgr->renderSlotLookupTable, key, &vecA, &vecB);
    if (link != NULL) {
        AnimSkeleton *rec = LookupRenderSlotKeyRecordSlow(mgr->renderSlotLookupTable, key, link->skeletonData);
        *(RawWords8 *) &link->skeletons[0] = *(RawWords8 *) rec;
    } else {
        s32 size;
        MsfFile *blob = LoadDvdAssetEntry(msfPath, &size);

        if (blob != NULL) {
            s32 off1 = blob->modelOffset;
            s32 off2 = blob->skeletonOffset;

            link = InsertRenderSlotKeyRecordFast(mgr->renderSlotLookupTable, key, (u8 *) blob + off1, off2 - off1, &vecA, &vecB);
            if (link != NULL) {
                s32 off2b = blob->skeletonOffset;
                s32 off3 = blob->endOffset;
                AnimSkeleton *rec = InsertRenderSlotKeyRecordSlow(mgr->renderSlotLookupTable, key, (u8 *) blob + off2b, off3 - off2b, link->skeletonData);
                *(RawWords8 *) &link->skeletons[0] = *(RawWords8 *) rec;
            }

            Z_Free(blob);
        }
    }

    actor = AllocActorSlot(mgr->actorPool);
    *(RawWords3 *) &actor->extentMin.x = vecA;
    *(RawWords3 *) &actor->extentMax.x = vecB;
    actor->param2 = 0;
    actor->type = ACTOR_TYPE_RENDER_SLOT;

    LinkPoolNode(g_scene->poolNodeListHead, actor);

    extraData = (RenderSlotExtraData *) AllocExtraBuffer(actor, 0x180, 0);
    {
        f32 scale = 1.0f;
        extraData->scale = scale;
        extraData->pendingAnim = -1;
        extraData->animSpeed = scale;
    }
    extraData->link = link;
    extraData->unkE0 = link->firstTexIndex;
    extraData->unkE2 = link->firstTexBindingIndex;
    if (link != NULL) {
        extraData->vertexBuffer = AllocShapeVertexBuffer(link);
    }
    SwitchAnimChannel(actor, 0);

    return actor;
}

/**
 * @note Address: 0x800B1D88
 * @note Size: 0xB8
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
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

    ctx->shapeIndex = 0;
    ctx->type = ACTOR_TYPE_RENDER_SLOT;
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
 * @note Address: 0x800B1C58
 * @note Size: 0x130
 * @note Match: 96.05% (fuzzy) 21 (objcmp) 21 (rawdiff)
 *
 * The shared pool-node release hook: registered via
 * InitScene's `SetPoolNodeReleaseHook((PoolNodeReleaseFunc) PoolNodeReleaseHook)`,
 * and invoked as `g_poolNodeReleaseHook(n)` from
 * game/ReleasePoolNode.c's own `ReleasePoolNode` right before it
 * frees `n`'s own generic +0x74 extra-data buffer - confirming the real
 * signature takes the released node itself (NOT `void(void)`, the stale
 * placeholder this file's header previously declared). Switches on the
 * node's own +0x16 "actor type" byte (the SAME byte
 * ReleaseActorPoolNode and game/ReleasePoolNode.c's own
 * ReleasePoolNode already inspect) to run per-actor-kind teardown of
 * whatever sub-resources that kind owns, before the generic +0x74 free:
 *  - type 3 or 0xC: if flag bit 0x04000000 of +0x10 is set, frees (and
 *    clears) +0x74's own +0xC sub-buffer.
 *  - type 4: if the slot's model has a second skeleton's data, frees it
 *    and tears that skeleton down via FreeAnimSkeleton, then always
 *    calls FreeActorVertexBuffer(node) (clears +0x74's own +0xD0
 *    and frees its +0xDC if set).
 *  - type 5 or 6: 4 consecutive Task* slots at +0x68/+0x6C/+0x70/+0x74
 *    are each freed via FreeTaskFromPool and cleared if non-NULL (the
 *    SAME task-pool release FreeTaskFromPool's own comment already
 *    names this exact call site as its "sole bl caller").
 *  - type 7 (the course mesh): frees +0x74 via FreeOctreeRoot (the
 *    OctreeRoot's own teardown helper) and clears +0x74.
 *  - type 8: if +0x74's own +4 byte is 0x12 or 0x13, frees (but does
 *    NOT clear) +0x74's own +0x1C sub-buffer.
 *  - type 9/10/11: no-op (a real jump-table entry pointing at the plain
 *    epilogue, not merged into the out-of-range default path).
 *  - type 0xD: forwards to RemoveActorSoundEmitter(node) (already-landed;
 *    forwards again to the still-undecompiled ForwardToSndRemoveEmitter).
 *  - anything else (a bounds check on `(type - 3) > 10` unsigned, before
 *    the jump table is even indexed): no-op.
 * `node` is a real `Actor*` (game/Actor.h); type-4's own +0xD0 sub-buffer
 * is the confirmed `RenderSlotExtraData.link` field (game/
 * RenderSlotExtraData.h).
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
    case ACTOR_TYPE_CODED:
    case ACTOR_TYPE_ANIM_BLEND:
        if (actor->flags & ACTOR_FLAG_ANIM_BLEND) {
            if (((MotionFrames *) actor->extraData)->vertexBuffer != NULL) {
                Z_Free(((MotionFrames *) actor->extraData)->vertexBuffer);
                ((MotionFrames *) actor->extraData)->vertexBuffer = NULL;
            }
        }
        break;
    case ACTOR_TYPE_RENDER_SLOT: {
        RenderSlotExtraData *extraData = (RenderSlotExtraData *) actor->extraData;
        ParsedBlobHeader *model = extraData->link;

        if (model->skeletonData[1] != NULL) {
            Z_Free(model->skeletonData[1]);
            FreeAnimSkeleton(&model->skeletons[1]);
        }
        FreeActorVertexBuffer((Actor *) node);
        break;
    }
    case ACTOR_TYPE_COURSE_MESH:
        FreeOctreeRoot(actor->extraData);
        actor->extraData = NULL;
        break;
    case ACTOR_TYPE_SOUND_EMITTER:
        RemoveActorSoundEmitter(actor);
        break;
    case ACTOR_TYPE_PARTICLE:
    case ACTOR_TYPE_PARTICLE_POOL: {
        s32 i;

        for (i = 0; i < 4; i++, node += 4) {
            if (((Actor *) node)->particleTasks[0] != NULL) {
                FreeTaskFromPool(((Actor *) node)->particleTasks[0]);
                ((Actor *) node)->particleTasks[0] = NULL;
            }
        }
        break;
    }
    case ACTOR_TYPE_MOTION: {
        MotionNodeState *sub = (MotionNodeState *) actor->extraData;
        u32 kind = sub->kind;

        if (kind == MOTION_KIND_FRAMES || kind == MOTION_KIND_SEQUENCE) {
            if (sub->u.frames.vertexBuffer != NULL) {
                Z_Free(sub->u.frames.vertexBuffer);
            }
        }
        break;
    }
    }
}

/**
 * @note Address: 0x800B1B38
 * @note Size: 0x120
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 3 (rawdiff)
 *
 * Ground-snap step run as the last part of "finalize a freshly spawned
 * actor" (called by WorldHubStateInit, LevelStateAttractMode,
 * LevelStateStrokePlay, SpawnCharacterActor, always right
 * after the actor's own position/scale fields are set up) - picks a
 * candidate ground Y for `entity` from up to 2 independent height sources
 * and, if it clears a sentinel floor, writes it into `entity`'s own
 * position Y (`entity+0x3c`).
 *
 * Source 1: `g_scene->octree` (a collision/ground-probe context,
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
    Actor *e = entity;
    void *ctx = g_scene->octree;
    f32 candidate;
    GroundProbe probe;
    s32 bits;

    if (ctx == NULL || FindNearestNodeAndStoreResult(ctx, &e->pos, &candidate) == 0) {
        candidate = -3.4028235e+38f;
    }

    probe.pos = e->pos;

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
        e->pos.y = candidate;
    }

    return TRUE;
}

/**
 * @note Address: 0x800B19FC
 * @note Size: 0x13C
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 3 (rawdiff)
 *
 * The actor system's generic allocator (see ActorSpawnQueue for
 * the same g_scene "scene" global - this pulls from its
 * +0x48 pool via AllocActorSlot). A switch on `type`
 * (3-13; anything else returns NULL immediately) decides a per-type "extra data" size to attach
 * via AllocExtraBuffer: 0 for most types, a fixed 0x120 for type 8, a
 * dynamic value from GetSfxEmitterExtraDataSize() (always 0x84 in this build) for type
 * 13, or an outright NULL return for types 7/9/11/12 (valid range, but
 * explicitly rejected). After allocating the base actor and setting its
 * type (+0x16) and `param2` (+0x14 - the generic per-type index; most callers
 * pass -1, SpawnGimmickModels passes the template's own value, OpAllocActor a
 * VM word), always ORs flag bit 0x40 into
 * +0x10 and calls LinkPoolNode(initData, actor) - this is the same
 * intrusive-pool-list link primitive used by game/PoolNodeList.c/
 * InitActorFromTemplate, here treating `initData` as an optional
 * "owner" node - passed through unless it's the sentinel -1 or a plain
 * NULL, in which case NULL is passed instead. Types 5/6 additionally
 * default 3 floats (+0x68/+0x6C/+0x70) to 0.0f and OR in flag
 * bit 0x80000000; type 8 just clears a byte at +0x17; every other
 * reachable type leaves the pool allocation's own zeroed/prior contents
 * untouched past that point. Called from game/SpawnGlowRingNode.c
 * (type 5), AllocRenderSlotEntry (type 8), and
 * game/KeroNatives.c (type from caller).
 */
Actor *AllocActor(s32 type, u32 initData, s32 param2) {
    Actor *actor;
    u32 extraSize = 0;

    switch (type) {
    case ACTOR_TYPE_CODED:
    case ACTOR_TYPE_RENDER_SLOT:
    case ACTOR_TYPE_PARTICLE:
    case ACTOR_TYPE_PARTICLE_POOL:
    case ACTOR_TYPE_CALLBACK_DRAW:
        break;
    case ACTOR_TYPE_MOTION:
        extraSize = 0x120;
        break;
    case ACTOR_TYPE_SOUND_EMITTER:
        extraSize = GetSfxEmitterExtraDataSize();
        break;
    case ACTOR_TYPE_COURSE_MESH:
    case ACTOR_TYPE_COLLISION_STOP:
    case ACTOR_TYPE_BAKED:
    case ACTOR_TYPE_ANIM_BLEND:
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

        actor->flags |= ACTOR_FLAG_HIDDEN;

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
 * @note Address: 0x800B1588
 * @note Size: 0x450
 *
 * Moves each node's position by `offset`. Does not descend below nodes in
 * type 9.
 * @note Match: 100%
 */
void TranslateCollisionTree(Actor *node, Vec *offset, BOOL withSiblings) {
    AddVecInPlace(&node->pos, offset);
    if (node->type != ACTOR_TYPE_COLLISION_STOP && node->child != NULL) {
        TranslateCollisionTree(node->child, offset, TRUE);
    }
    if (withSiblings && node->next != NULL) {
        TranslateCollisionTree(node->next, offset, TRUE);
    }
}

/**
 * @note Address: 0x800B1094
 * @note Size: 0x4F4
 *
 * Rotates each node's basis by `rot` and marks it rotated. Does not
 * descend below nodes in type 9.
 * @note Match: 100%
 */
void RotateCollisionTree(Actor *node, Mtx rot, BOOL withSiblings) {
    RotateVectors(rot, &node->basisRow0, &node->basisRow0, 3);
    node->flags |= ACTOR_FLAG_ROTATED;
    if (node->type != ACTOR_TYPE_COLLISION_STOP && node->child != NULL) {
        RotateCollisionTree(node->child, rot, TRUE);
    }
    if (withSiblings && node->next != NULL) {
        RotateCollisionTree(node->next, rot, TRUE);
    }
}

/**
 * @note Address: 0x800B0D84
 * @note Size: 0x310
 * @note Match: 100%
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

/* Walks over a collision node, its descendants (child/next links) and, if
 * withSiblings, its following siblings. MWCC inlines each walk into itself
 * three levels deep. */

/**
 * @note Address: 0x800B0A70
 * @note Size: 0x314
 * @note Match: 100%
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
 * @note Address: 0x800B0A2C
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Flags the chain of group nodes (type 2 or 9) above `actor` with
 * `mask`, nearest first. It stops at the first ancestor that is not a group
 * node or that already has every bit of `mask`.
 */
void FlagAncestorGroups(Actor *actor, u32 mask) {
    Actor *node;

    for (node = actor->parent; node != NULL; node = node->parent) {
        s32 state = node->type;

        if (state != 2 && state != 9) {
            return;
        }
        if ((node->flags & mask) == mask) {
            return;
        }
        node->flags |= mask;
    }
}

/**
 * @note Address: 0x800B09FC
 * @note Size: 0x30
 * @note Match: 100%
 *
 * If the parent of `actor` is a group node (type 2 or 9), flags it
 * with 0x01000000.
 */
void FlagParentGroup(Actor *actor) {
    Actor *node = actor->parent;

    if (node != NULL) {
        s32 state = node->type;
        if (state == 2 || state == 9) {
            node->flags |= ACTOR_FLAG_BOUNDS_DIRTY;
        }
    }
}

/**
 * @note Address: 0x800B08E8
 * @note Size: 0x114
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 4 (rawdiff)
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
    NormalizeVec3((Vec *) dst[2]);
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
