#include <dolphin/types.h>
#include "game/MotionNodeState.h"
#include "game/InvokeOptionalFieldCallback.h"
#include "game/Motion.h"
#include "game/MotionNodeOps.h"
#include "game/SpinMotion.h"
#include "game/UpdateFollowMotion.h"
#include "game/ActorAlloc.h"
#include "game/ShapeRecord.h"
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"

#include "game/MathConstants.h"
#include "game/Scene.h"
#include "game/PoolNodeList.h"
#include "game/ReleasePoolNode.h"
#include "game/ActorTreeOps.h"
#include "game/Actor.h"
#include "game/AnimBlendState.h"
#include "game/ActorType8ExtraData.h"
#include "doom/z_zone.h"
#include "game/PsVec.h"
#include "game/macros.h"

/**
 * @note Address: 0x8002F628
 * @note Size: 0x2B0
 * @note Match: 93.83% (fuzzy)
 *
 * Allocates a new 8-byte actor via AllocActor(8, ctx, -1) (the same
 * "linked helper actor" shape as game/AllocActorType8Kind12.c/
 * game/AllocActorWithBytes.c). If `ctx`'s own +0x16 byte reads 0xC,
 * links the new actor into ctx's OWN existing extra-data sub-struct
 * (ctx+0x74) at +0x18 (a child-actor back-pointer), copies ctx's own
 * +0x14 index into it twice (+0/+2), plus a couple of fixed defaults
 * (+4/+0xc/+0x10), and sets bit 0x04000000 in ctx's own +0x10 flags
 * word. Otherwise, redirects ctx's OWN +0x74 extra-data pointer to
 * point 0x10 bytes into the NEW actor's own extra-data instead (ctx
 * "borrows" a slice of the new actor's own sub-struct as its own extra-
 * data from now on), and sets bits 0x84000000 in ctx's +0x10 flags word
 * instead.
 *
 * Either way, then stamps the new actor's own extra-data sub-struct
 * (newActor+0x74) with a fixed batch of fields (a "type 0x12" tag at
 * +4, zeroed +0xc8/+0xcc, a repeated float constant at +0xc4, ctx's own
 * +0x14 index copied to +0x10/+0x12, zeroed +0x1c/+0x20), then re-reads
 * the SAME sub-struct pointer fresh (this project's established
 * re-fetch idiom - never cache a re-read pointer field even when the
 * value can't have changed, see AllocActorType8Kind12.c's own doc comment) to
 * stamp a second batch of fields (+5/+8/+0xc/+6/+0x28/+0x25/+0x24/+0x14).
 *
 * Looks up ctx's shape (its +0x14 index into g_scene->shapeTable), sums
 * its primitives' vertex counts and ORs their flags (masked to just bit
 * 0x2) (retail auto-unrolls this as an 8-wide loop; reproduced
 * here as a plain `for`). If the sum is positive, allocates
 * `sum * (24 or 20)` bytes via Z_Malloc (24 if the OR'd mask has
 * bit 0x2 set, else 20) and stores the buffer pointer into whichever
 * sub-struct is NOW at ctx's own +0x74 (re-read fresh, so this targets
 * the redirected sub-struct in the "else" branch above) at +0xC, plus
 * the element size at +0x10 if the allocation succeeded. Returns the
 * newly allocated actor pointer.
 *
 * The new actor's own kind-0x12 extra-data sub-struct is now real
 * `ActorType8Kind12Data` field access (`include/game/ActorType8ExtraData.h`,
 * cross-referenced against sibling consumer game/AllocActorType8Kind12.c).
 * For a tree state 0xC actor, the extra data starts with an AnimBlendState,
 * which this fills in and points at the new shape child.
 *
 * Confirmed real single-argument signature via ground-truth disasm of
 * the function's own body: the incoming r4 (a second argument some
 * real callers - InitWaterSplash, passing a literal 2 - set up) is
 * NEVER read here - r4 is overwritten (forwarded into AllocActor's own
 * 2nd arg slot as a copy of r3/ctx, not the incoming r4) before any
 * possible use. This is a genuine dead trailing argument some callers
 * happen to pass and others correctly omit, not a dropped-argument bug
 * - cross-checked against all 6 real call sites project-wide via
 * find_bl_callers against the retail DOL
 * (game/KeroNatives_8002C040.c,
 * game/InitChomp.c (InitChomp),
 * InitWaterSplash, plus 3 more real single-argument call sites at
 * 0x80036fb8/0x80037b6c/0x800425dc/0x8004cf8c/0x8004cf98/0x800592d4/
 * 0x80059454/0x800595d4/0x8005ac4c/0x80060c20/0x80077770/0x8007777c/
 * 0x80077788/0x80077794 - every single one of the 17 total real `bl`
 * sites in the retail DOL sets up only r3).
 *
 * `kind` is an s32 because retail compares it with a signed cmpwi; the
 * fuzzy score is lower than with a u8 local, but no instruction is.
 */
Actor *AllocChildActorWithShapeRecordBuffer(Actor *arg) {
    Actor *actor = AllocActor(8, (u32) arg, -1);
    s32 kind = arg->treeState;
    ActorType8Kind12Data *newExtra = (ActorType8Kind12Data *) actor->extraData;
    ShapeRecord *shape;
    ShapePrimitive *prim;
    u16 count;
    s32 sum;
    s32 orMask;

    if (kind == 0xC) {
        u16 idx = arg->shapeIndex;
        AnimBlendState *ctxExtra = arg->extraData;
        ctxExtra->shapeChild = actor;
        ctxExtra->toShape = idx;
        ctxExtra->fromShape = idx;
        ctxExtra->weight = 0.0f;
        ctxExtra->vertexBuffer = NULL;
        ctxExtra->vertexStride = 0;
        arg->flags |= ACTOR_FLAG_ANIM_BLEND;
    } else {
        arg->extraData = (u8 *) newExtra + 0x10;
        arg->flags |= 0x84000000;
    }

    sum = 0;
    orMask = 0;
    newExtra->kind = 0x12;
    newExtra->callback = NULL;
    newExtra->callbackArg = NULL;
    {
        /* Loaded once here and reused for every later same-value store in
         * this straight-line common section (matches retail's own f1
         * register reuse across all 3 of these writes) - distinct from
         * the SEPARATE 0.0f load inside the `kind == 0xC` branch
         * above, which only executes conditionally. */
        f32 constA = 0.0f;
        u16 idx2;

        newExtra->unkC4 = constA;
        idx2 = arg->shapeIndex;
        newExtra->unk10 = newExtra->unk12 = idx2;
        newExtra->unk1C = 0;
        newExtra->unk20 = 0;

        {
            ActorType8Kind12Data *newExtra2 = (ActorType8Kind12Data *) actor->extraData;
            newExtra2->unk5 = 0;
            newExtra2->unk8 = constA;
            newExtra2->unkC = 1.0f;
            newExtra2->unk6 = 0x2000;
            newExtra2->unk28 = 0;
            newExtra2->unk25 = 0;
            newExtra2->unk24 = 0;
            newExtra2->unk14 = constA;
        }
    }

    shape = g_scene->shapeTable->entries[arg->shapeIndex].shape;
    count = shape->primitiveCount;
    prim = &shape->firstPrimitive;

    {
        s32 i;
        for (i = 0; i < (s32) count; i++) {
            sum += prim->vertexCount;
            orMask |= prim->flags & 2;
            prim = (ShapePrimitive *) ((u8 *) prim + prim->size);
        }
    }

    if (sum > 0) {
        s32 elemSize = (orMask & 2) ? 0x18 : 0x14;
        void *buf = Z_Malloc(sum * elemSize);
        MotionFrames *dstExtra = arg->extraData;
        dstExtra->vertexBuffer = buf;
        if (buf != NULL) {
            dstExtra->vertexStride = elemSize;
        }
    }

    return actor;
}

/**
 * @note Address: 0x8002F5C0
 * @note Size: 0x68
 * @note Match: 100.00% (fuzzy)
 *
 * Per-actor pool-node teardown: `*nodeRef` is the actor object itself
 * (`+0x74` is the extra-data buffer pointer, `+0x10`'s bit
 * 0x80000000 is the "borrowed, don't free" flag). If the actor's own
 * type byte (`+0x16`, real `s8`) is exactly 0xC, only clears flag bit
 * 0x04000000; otherwise also clears `+0x74` to 0 (without freeing
 * whatever it pointed to) and clears both 0x04000000 and 0x80000000.
 * Always finishes by calling ReleasePoolNode via g_scene's
 * own pool, passing its `+0x48` allocator context.
 */
void ReleaseActorPoolNode(void **nodeRef) {
    Actor *actor = *(Actor **) nodeRef;

    if ((s8) actor->type == 0xC) {
        actor->flags &= ~ACTOR_FLAG_ANIM_BLEND;
    } else {
        actor->extraData = NULL;
        actor->flags &= 0x7BFFFFFF;
    }

    ReleasePoolNode(g_scene->actorPool, nodeRef);
}

/**
 * @note Address: 0x8002F588
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Initializes a record pointed to by arg0's own +0x74 field: clears
 * its +5 byte, sets +8/+0xC f32 fields to 0.0f/1.0f (and
 * +0x14 to the same value as +8), sets +6 s16 to 0x2000, and clears
 * +0x28 s16/+0x25/+0x24 bytes. The 1.0f load needs its own
 * named local (`value2`) declared before `record`/`value`, with the
 * load itself positioned right after the +5 byte clear, to match
 * retail's real instruction order.
 */
void ResetMotionPlayback(void *arg0) {
    f32 value2;
    MotionNodeState *record = ((Actor *) arg0)->extraData;
    f32 value = 0.0f;

    record->easing = 0;
    value2 = 1.0f;
    record->time = value;
    record->duration = value2;
    record->flags = MOTION_FLAG_DONE;
    record->u.frames.repeatsLeft = 0;
    record->u.frames.count = 0;
    record->u.frames.index = 0;
    record->u.frames.blend = value;
}

/**
 * @note Address: 0x8002F544
 * @note Size: 0x44
 * @note Match: 100.00% (fuzzy)
 *
 * Appends `frame`, held for `duration` seconds, with `mode` to the frame
 * sequence of `actor`'s motion node. Retail reads the first index through
 * the node state and the rest through the MotionFrames pointer.
 */
void AppendMotionFrame(void *actor, u16 frame, f32 duration, s32 mode) {
    MotionNodeState *state = (MotionNodeState *) ((Actor *) actor)->extraData;
    MotionFrames *frames = &state->u.frames;

    frames->frames[state->u.frames.count] = frame;
    frames->durations[frames->count] = duration;
    frames->modes[frames->count] = mode;
    frames->count++;
}

/**
 * @note Address: 0x8002F538
 * @note Size: 0xC
 * @note Match: 100.00% (fuzzy)
 *
 * Stores a s16 into the actor's own extra-data buffer at +0x28. Reached
 * only through g_keroNatives via game/ForwardTwoValues2.c,
 * which forwards 2 raw stack values as (actor, value).
 */
void *SetActorExtraDataShortField0x28(Actor *actor, s32 value) {
    MotionNodeState *extraData = actor->extraData;
    extraData->u.frames.repeatsLeft = value;
    return extraData;
}

/**
 * @note Address: 0x8002F4D0
 * @note Size: 0x68
 * @note Match: 100.00% (fuzzy)
 *
 * Allocates a type 8 actor from `initData` and fills its extra data as
 * kind 0x12; returns the actor (its script op stores it as the result).
 */
Actor *AllocActorType8Kind12(s32 initData) {
    Actor *actor = AllocActor(8, initData, -1);
    ActorType8Kind12Data *extra;
    f32 a, b;

    extra = (ActorType8Kind12Data *) actor->extraData;
    extra->kind = 0x12;
    a = 0.0f;
    b = 1.0f;
    extra = (ActorType8Kind12Data *) actor->extraData;
    extra->unk5 = 0;
    extra->unk8 = a;
    extra->unkC = b;
    extra->unk6 = 0x2000;
    extra->unk2A = 0;
    ((u8 *) extra)[0x29] = 0;
    ((u8 *) extra)[0x28] = 0;
    return actor;
}

/**
 * @note Address: 0x8002F4A4
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Sole caller is OpReleasePoolNodeFromScene, one of the per-actor-type
 * dispatch table's forwarding wrappers.
 */
void ReleasePoolNodeFromScene(s32 arg0) {
    ReleasePoolNode(g_scene->actorPool, (void *) arg0);
}

/**
 * @note Address: 0x8002F2F0
 * @note Size: 0x1B4
 * @note Match: 100.00% (fuzzy)
 *
 * Returns the vertices of `from` blended toward `to` by `t`: `from`'s or
 * `to`'s own vertices at the ends of the range, otherwise `dst` filled
 * with the lerped positions and normals (colors copied from `from`), in
 * which case `from`'s bounds are refitted to the blended positions.
 *
 * The bounds stay in paired-single registers for the whole loop and are
 * widened with ps_sub/ps_sel, so each vertex is one asm block on register
 * variables: a PsPair passed through C assignments is copied with fmr,
 * which moves only ps0 and would drop the y lanes. The loop is written out
 * once per vertex layout, as in retail. Other compilers take the scalar
 * version below.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C). Its loads and
 * stores convert through GQR 6, which only psq_l/psq_st can do.
 */
#ifdef __MWERKS__ // clang-format off
void *BlendShapePrimitiveVertices(register void *dst, register ShapePrimitive *from, register ShapePrimitive *to,
                                  register f32 t) {
    register PsPair minXY;
    register PsPair minZ;
    register PsPair maxXY;
    register PsPair maxZ;
    register f32 *seed;
    s32 i;

    if (t <= 0.0f) {
        return from->vertices;
    }
    if (t >= 1.0f) {
        return to->vertices;
    }

    seed = g_emptyBoundsSeed;
    asm {
        psq_l maxXY, 0(seed), 0, 0
        psq_l minXY, 8(seed), 0, 0
        ps_mr maxZ, maxXY
        ps_mr minZ, minXY
    }
    if (!(from->flags & SHAPE_PRIMITIVE_HAS_COLOR)) {
        register ShapeSkinVertex *out = dst;
        register ShapeSkinVertex *a = (ShapeSkinVertex *) from->vertices;
        register ShapeSkinVertex *b = (ShapeSkinVertex *) to->vertices;
        register PsPair axy;
        register PsPair az;
        register PsPair bxy;
        register PsPair bz;

        for (i = 0; i < from->vertexCount; i++) {
            asm {
                psq_l     axy, ShapeSkinVertex.pos(a), 0, 0
                psq_l     bxy, ShapeSkinVertex.pos(b), 0, 0
                psq_l     az, ShapeSkinVertex.pos.z(a), 1, 0
                psq_l     bz, ShapeSkinVertex.pos.z(b), 1, 0
                ps_sub    bxy, bxy, axy
                ps_sub    bz, bz, az
                ps_madds0 bxy, bxy, t, axy
                ps_madds0 bz, bz, t, az
                ps_sub    axy, minXY, bxy
                psq_st    bxy, ShapeSkinVertex.pos(out), 0, 0
                ps_sub    az, minZ, bz
                psq_st    bz, ShapeSkinVertex.pos.z(out), 1, 0
                ps_sel    minXY, axy, bxy, minXY
                ps_sub    axy, maxXY, bxy
                ps_sel    minZ, az, bz, minZ
                ps_sub    az, maxZ, bz
                ps_sel    maxXY, axy, maxXY, bxy
                ps_sel    maxZ, az, maxZ, bz
                psq_l     axy, ShapeSkinVertex.normal(a), 0, 6
                psq_l     az, ShapeSkinVertex.normal.z(a), 1, 6
                psq_l     bxy, ShapeSkinVertex.normal(b), 0, 6
                psq_l     bz, ShapeSkinVertex.normal.z(b), 1, 6
                ps_sub    bxy, bxy, axy
                ps_sub    bz, bz, az
                ps_madds0 bxy, bxy, t, axy
                ps_madds0 bz, bz, t, az
                psq_st    bxy, ShapeSkinVertex.normal(out), 0, 6
                psq_st    bz, ShapeSkinVertex.normal.z(out), 1, 6
            }
            out++;
            a++;
            b++;
        }
    } else {
        register ShapeColorVertex *out = dst;
        register ShapeColorVertex *a = (ShapeColorVertex *) from->vertices;
        register ShapeColorVertex *b = (ShapeColorVertex *) to->vertices;
        register PsPair axy;
        register PsPair az;
        register PsPair bxy;
        register PsPair bz;

        for (i = 0; i < from->vertexCount; i++) {
            asm {
                psq_l     axy, ShapeColorVertex.pos(a), 0, 0
                psq_l     bxy, ShapeColorVertex.pos(b), 0, 0
                psq_l     az, ShapeColorVertex.pos.z(a), 1, 0
                psq_l     bz, ShapeColorVertex.pos.z(b), 1, 0
                ps_sub    bxy, bxy, axy
                ps_sub    bz, bz, az
                ps_madds0 bxy, bxy, t, axy
                ps_madds0 bz, bz, t, az
                ps_sub    axy, minXY, bxy
                psq_st    bxy, ShapeColorVertex.pos(out), 0, 0
                ps_sub    az, minZ, bz
                psq_st    bz, ShapeColorVertex.pos.z(out), 1, 0
                ps_sel    minXY, axy, bxy, minXY
                ps_sub    axy, maxXY, bxy
                ps_sel    minZ, az, bz, minZ
                ps_sub    az, maxZ, bz
                ps_sel    maxXY, axy, maxXY, bxy
                ps_sel    maxZ, az, maxZ, bz
                psq_l     axy, ShapeColorVertex.normal(a), 0, 6
                psq_l     az, ShapeColorVertex.normal.z(a), 1, 6
                psq_l     bxy, ShapeColorVertex.normal(b), 0, 6
                psq_l     bz, ShapeColorVertex.normal.z(b), 1, 6
                ps_sub    bxy, bxy, axy
                ps_sub    bz, bz, az
                ps_madds0 bxy, bxy, t, axy
                ps_madds0 bz, bz, t, az
                psq_st    bxy, ShapeColorVertex.normal(out), 0, 6
                psq_st    bz, ShapeColorVertex.normal.z(out), 1, 6
            }
            out->color = a->color;
            out++;
            a++;
            b++;
        }
    }
    asm {
        psq_st minXY, ShapePrimitive.min(from), 0, 0
        psq_st minZ, ShapePrimitive.min.z(from), 1, 0
        psq_st maxXY, ShapePrimitive.max(from), 0, 0
        psq_st maxZ, ShapePrimitive.max.z(from), 1, 0
    }
    return dst;
}
#else // clang-format on
void *BlendShapePrimitiveVertices(void *dst, ShapePrimitive *from, ShapePrimitive *to, f32 t) {
    BOOL hasColor = (from->flags & SHAPE_PRIMITIVE_HAS_COLOR) != 0;
    s32 stride = hasColor ? sizeof(ShapeColorVertex) : sizeof(ShapeSkinVertex);
    u8 *out = dst;
    u8 *srcA = (u8 *) from->vertices;
    u8 *srcB = (u8 *) to->vertices;
    Vec min;
    Vec max;
    s32 i;

    if (t <= 0.0f) {
        return from->vertices;
    }
    if (t >= 1.0f) {
        return to->vertices;
    }

    min.x = min.z = g_emptyBoundsSeed[2];
    min.y = g_emptyBoundsSeed[3];
    max.x = max.z = g_emptyBoundsSeed[0];
    max.y = g_emptyBoundsSeed[1];

    for (i = 0; i < from->vertexCount; i++) {
        ShapeSkinVertex *va = (ShapeSkinVertex *) srcA;
        ShapeSkinVertex *vb = (ShapeSkinVertex *) srcB;
        ShapeSkinVertex *vo = (ShapeSkinVertex *) out;

        vo->pos.x = va->pos.x + (vb->pos.x - va->pos.x) * t;
        vo->pos.y = va->pos.y + (vb->pos.y - va->pos.y) * t;
        vo->pos.z = va->pos.z + (vb->pos.z - va->pos.z) * t;
        vo->normal.x = (s16) (va->normal.x + (vb->normal.x - va->normal.x) * t);
        vo->normal.y = (s16) (va->normal.y + (vb->normal.y - va->normal.y) * t);
        vo->normal.z = (s16) (va->normal.z + (vb->normal.z - va->normal.z) * t);
        if (hasColor) {
            ((ShapeColorVertex *) out)->color = ((ShapeColorVertex *) srcA)->color;
        }

        min.x = MIN(min.x, vo->pos.x);
        min.y = MIN(min.y, vo->pos.y);
        min.z = MIN(min.z, vo->pos.z);
        max.x = MAX(max.x, vo->pos.x);
        max.y = MAX(max.y, vo->pos.y);
        max.z = MAX(max.z, vo->pos.z);

        out += stride;
        srcA += stride;
        srcB += stride;
    }

    from->min = min;
    from->max = max;
    return dst;
}
#endif
