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
#include "doom/z_zone.h"
#include "game/PsVec.h"
#include "game/macros.h"

/**
 * @note Address: 0x8002F628
 * @note Size: 0x2B0
 * @note Match: 96.47% (fuzzy) 144 (objcmp) 144 (rawdiff)
 *
 * Allocates a motion node under `ctx` (a frame-sequence node, MOTION_KIND_FRAMES) that
 * animates `ctx`'s shape. For a type 0xC (ACTOR_TYPE_ANIM_BLEND) actor, `ctx`'s extra data starts with an
 * AnimBlendState, which this fills in and points at the new shape child; otherwise `ctx`
 * borrows the new node's frame block (extraData + 0x10) as its own extra data. The new node
 * is zeroed except for its frame, nextFrame (both `ctx`'s shape index), a 1.0 duration and
 * the DONE flag. If the shape has vertices, a skinned vertex buffer (0x14 or 0x18 bytes a
 * vertex) is allocated and stored in whichever frame block `ctx` now points at.
 *
 * Single-argument signature via retail disasm of the function's own body: the
 * incoming r4 (a second argument some real callers - InitWaterSplash, passing
 * a literal 2 - set up) is NEVER read here - r4 is overwritten (forwarded
 * into AllocActor's own 2nd arg slot as a copy of r3/ctx, not the incoming
 * r4) before any possible use. This is a genuine dead trailing argument some
 * callers happen to pass and others correctly omit, not a dropped-argument
 * bug
 * - cross-checked against all 6 real call sites project-wide via
 * find_bl_callers against the retail DOL
 * (KeroNatives_8002C040,
 * InitChomp (InitChomp),
 * InitWaterSplash, plus 3 more real single-argument call sites at
 * 0x80036fb8/0x80037b6c/0x800425dc/0x8004cf8c/0x8004cf98/0x800592d4/
 * 0x80059454/0x800595d4/0x8005ac4c/0x80060c20/0x80077770/0x8007777c/
 * 0x80077788/0x80077794 - every single one of the 17 total real `bl`
 * sites in the retail DOL sets up only r3).
 *
 * `kind` is an s32 because retail compares it with a signed cmpwi; the
 * fuzzy score is lower than with a u8 local, but no instruction is.
 *
 * NonMatching: retail's loop counter shares the zero register of the NULL
 * stores, which renumbers every register after it. The shape index read
 * after the shapeChild store, the shared sum/orMask zero and the reread of
 * `arg->extraData` at the end follow retail's instructions even though
 * they raise the differing-word count.
 */
Actor *AllocChildActorWithShapeRecordBuffer(Actor *arg) {
    Actor *actor = AllocActor(ACTOR_TYPE_MOTION, (u32) arg, -1);
    s32 kind = arg->type;
    MotionNodeState *newExtra = (MotionNodeState *) actor->extraData;
    ShapeRecord *shape;
    ShapePrimitive *prim;
    u16 count;
    s32 sum;
    s32 orMask;

    if (kind == 0xC) {
        AnimBlendState *ctxExtra = arg->extraData;
        u16 idx;

        ctxExtra->shapeChild = actor;
        idx = arg->shapeIndex;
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

    orMask = sum = 0;
    newExtra->kind = MOTION_KIND_FRAMES;
    newExtra->u.frames.onFrame = NULL;
    newExtra->u.frames.onFrameArg = NULL;
    {
        /* Loaded once here and reused for every later same-value store in
         * this straight-line common section (matches retail's own f1
         * register reuse across all 3 of these writes) - distinct from
         * the SEPARATE 0.0f load inside the `kind == 0xC` branch
         * above, which only executes conditionally. */
        f32 constA = 0.0f;
        u16 idx2;

        newExtra->u.frames.pause = constA;
        idx2 = arg->shapeIndex;
        newExtra->u.frames.frame = newExtra->u.frames.nextFrame = idx2;
        newExtra->u.frames.vertexBuffer = NULL;
        newExtra->u.frames.vertexStride = 0;

        {
            MotionNodeState *newExtra2 = (MotionNodeState *) actor->extraData;
            newExtra2->easing = MOTION_EASING_LINEAR;
            newExtra2->time = constA;
            newExtra2->duration = 1.0f;
            newExtra2->flags = MOTION_FLAG_DONE;
            newExtra2->u.frames.repeatsLeft = 0;
            newExtra2->u.frames.count = 0;
            newExtra2->u.frames.index = 0;
            newExtra2->u.frames.blend = constA;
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
        ((MotionFrames *) arg->extraData)->vertexBuffer = buf;
        if (buf != NULL) {
            ((MotionFrames *) arg->extraData)->vertexStride = elemSize;
        }
    }

    return actor;
}

/**
 * @note Address: 0x8002F5C0
 * @note Size: 0x68
 * @note Match: 100%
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

    if ((s8) actor->type == ACTOR_TYPE_ANIM_BLEND) {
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
 * @note Match: 100%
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
 * @note Match: 100%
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
 * @note Match: 100%
 *
 * Stores a s16 into the actor's own extra-data buffer at +0x28. Reached
 * only through g_keroNatives via ForwardTwoValues2,
 * which forwards 2 raw stack values as (actor, value).
 */
void *SetMotionFramesRepeats(Actor *actor, s32 value) {
    MotionNodeState *extraData = actor->extraData;
    extraData->u.frames.repeatsLeft = value;
    return extraData;
}

/**
 * @note Address: 0x8002F4D0
 * @note Size: 0x68
 * @note Match: 100%
 *
 * Allocates a motion node from `initData` and fills its extra data as
 * kind 0x12; returns the actor (its script op stores it as the result).
 */
Actor *AllocMotionFrames(s32 initData) {
    Actor *actor = AllocActor(ACTOR_TYPE_MOTION, initData, -1);
    MotionNodeState *extra;
    f32 a, b;

    extra = (MotionNodeState *) actor->extraData;
    extra->kind = MOTION_KIND_FRAMES;
    a = 0.0f;
    b = 1.0f;
    extra = (MotionNodeState *) actor->extraData;
    extra->easing = MOTION_EASING_LINEAR;
    extra->time = a;
    extra->duration = b;
    extra->flags = MOTION_FLAG_DONE;
    extra->u.sequence.repeatsLeft = 0;
    extra->u.sequence.index = extra->u.sequence.count = 0;
    return actor;
}

/**
 * @note Address: 0x8002F4A4
 * @note Size: 0x28
 * @note Match: 100%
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
 * @note Match: 100%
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
/**
 * @note Match: 100%
 */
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
