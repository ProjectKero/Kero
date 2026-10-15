#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stdlib.h>
#include "game/AlignedMtx44.h"
#include "game/ActorTreeOps.h"
#include "game/GimmickNatives.h"
#include "game/TrigPoly.h"
#include "game/CurveKey.h"
#include "game/CurveChannel.h"
#include "game/CurveTracks.h"
#include "game/EvaluatePackedCurve.h"
#include "game/GetVecTrackLastFrame.h"
#include "game/MathConstants.h"
#include "game/NormalizeVec2InPlace.h"
#include "game/MotionNodeState.h"
#include "game/InvokeOptionalFieldCallback.h"
#include "game/Motion.h"
#include "game/MotionNodeOps.h"
#include "game/SpinMotion.h"
#include "game/UpdateFollowMotion.h"
#include "game/MotionProgress.h"
#include "game/PsVec.h"
#include "game/QuatMath.h"
#include "game/NormalizeQuat.h"
#include "game/QuatSlerp.h"
#include "game/QuatToMtx44.h"
#include "game/CameraMatrices.h"
#include "game/RenderSlotExtraData.h"
#include "game/TransformPoints.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"
#include "game/Vec3Math.h"
#include "game/ShapeSkinning.h"

/* Motion time is counted in 4800ths of a second. */
#define MOTION_TICKS_PER_SECOND 4800.0f
#include "game/Actor.h"
#include "game/DrawItemList.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipeline.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/ShapeRecord.h"
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"
#include "game/DolphinRuntimeState.h"
#include <dolphin/os.h>
#include "game/RandomAndFloatSplitUtils.h"
#include "game/AnimBlendState.h"
#include "game/ActorSlots.h"

/* One quad of a model's face stream: four corners, each a vertex index and a
 * texture coordinate row index. */
typedef struct ScrollQuad {
    u16 vertex0;
    u16 uv0;
    u16 vertex1;
    u16 uv1;
    u16 vertex2;
    u16 uv2;
    u16 vertex3;
    u16 uv3;
} ScrollQuad;

/* The rows of a matrix that maps to a node's frame, the way TransformPoint
 * reads them: its basis rows, then its position. */
static inline void BuildNodeFrame(f32 m[16], Actor *node) {
    m[0] = node->basisRow0.x;
    m[1] = node->basisRow0.y;
    m[2] = node->basisRow0.z;
    m[3] = 0.0f;
    m[4] = node->basisRow1.x;
    m[5] = node->basisRow1.y;
    m[6] = node->basisRow1.z;
    m[7] = 0.0f;
    m[8] = node->basisRow2.x;
    m[9] = node->basisRow2.y;
    m[10] = node->basisRow2.z;
    m[11] = 0.0f;
    m[12] = node->pos.x;
    m[13] = node->pos.y;
    m[14] = node->pos.z;
    m[15] = 1.0f;
}

#pragma always_inline on
#pragma inline_max_size(2000)
#pragma inline_max_total_size(20000)
/* The row of texture coordinates `uv` as a float (1024 = 1.0). */
static inline f32 UvU(s16 *uv) {
    return PsLoadS16GQR6(&uv[0], 10);
}
#pragma always_inline reset
#pragma inline_max_size reset
#pragma inline_max_total_size reset

#pragma always_inline on
#pragma inline_max_size(2000)
#pragma inline_max_total_size(20000)
static inline f32 UvV(s16 *uv) {
    return PsLoadS16GQR6(&uv[1], 10);
}
#pragma always_inline reset
#pragma inline_max_size reset
#pragma inline_max_total_size reset

#pragma always_inline on
#pragma inline_max_size(2000)
#pragma inline_max_total_size(20000)
/* How position changes with the texture coordinate along the edge from
 * (from, tFrom) to (to, tTo): the position difference over the coordinate
 * difference, or nothing for an edge whose coordinate does not change.
 * SetEdgeRate stores it in `rate`; AddEdgeRate adds it, working in `tmp`. */
static inline void SetEdgeRate(Vec *rate, Vec *from, f32 tFrom, Vec *to, f32 tTo) {
    f32 dt = tTo - tFrom;

    if (__fabsf(dt) > 1e-05f) {
        SubScaleVec(rate, to, from, 1.0f / dt);
    } else {
        rate->x = rate->y = rate->z = 0.0f;
    }
}
#pragma always_inline reset
#pragma inline_max_size reset
#pragma inline_max_total_size reset

#pragma always_inline on
#pragma inline_max_size(2000)
#pragma inline_max_total_size(20000)
static inline void AddEdgeRate(Vec *rate, Vec *tmp, Vec *from, f32 tFrom, Vec *to, f32 tTo) {
    f32 dt = tTo - tFrom;

    if (__fabsf(dt) > 1e-05f) {
        SubScaleVec(tmp, to, from, 1.0f / dt);
        AddVecInPlace(rate, tmp);
    }
}
#pragma always_inline reset
#pragma inline_max_size reset
#pragma inline_max_total_size reset

#pragma always_inline on
#pragma inline_max_size(2000)
#pragma inline_max_total_size(20000)
/* The u and v tangents of the surface at the quad corner (p, uv), from its
 * edges to its two neighbours on the quad, (pa, uva) and (pb, uvb). */
static inline void CornerTangents(Vec *uTan, Vec *vTan, Vec *tmp, Vec *p, s16 *uv, Vec *pa, s16 *uva, Vec *pb,
                                  s16 *uvb) {
    SetEdgeRate(uTan, p, UvU(uv), pa, UvU(uva));
    AddEdgeRate(uTan, tmp, p, UvU(uv), pb, UvU(uvb));
    SetEdgeRate(vTan, p, UvV(uv), pb, UvV(uvb));
    AddEdgeRate(vTan, tmp, p, UvV(uv), pa, UvV(uva));
}
#pragma always_inline reset
#pragma inline_max_size reset
#pragma inline_max_total_size reset

/**
 * @note Address: 0x8003254C
 * @note Size: 0x140
 * @note Match: 100%
 *
 * The out-of-line copy of StepMotionProgress the motion updaters after it
 * call (UpdateMotionNode inlines its own): steps the state's timer by `dt`
 * and returns how far along the motion is, eased by its curve.
 */
f32 AdvanceMotionProgress(MotionNodeState *state, f32 dt) {
    return StepMotionProgress(state, dt);
}

/**
 * @note Address: 0x800321B0
 * @note Size: 0x39C
 * @note Match: 100%
 *
 * Kind 1 of UpdateMotionNode: a transition that moves the target (a node,
 * the scene's active camera, or a local target) by any combination of a
 * slide (like kind 5), a turn (like kind 6) and a change of field of view,
 * all by the same eased progress of the shared timer. Which of them run is
 * set by the low three flag bits.
 *
 * The turn's step from the last orientation is worked out but not used: the
 * matrix applied is built from the new orientation itself.
 */
void UpdateTransitionMotion(Actor *node, MotionNodeState *state, f32 dt) {
    Actor *target = (Actor *) state->target;

    if (target != NULL && MOTION_IS_RUNNING(state)) {
        f32 progress = StepMotionProgress(state, dt);

        if (state->flags & MOTION_FLAG_SLIDE) {
            Vec delta;
            Vec next;

            LerpVec3(&next, &state->u.slide.from, &state->u.slide.to, progress);
            SubVec(&delta, &next, &state->u.slide.current);
            state->u.slide.current = next;
            if (target == MOTION_TARGET_VIEW) {
                AddVecInPlace(&g_scene->activeView->camera.eye, &delta);
            } else if (state->flags & MOTION_FLAG_LOCAL) {
                AddVecInPlace(&((LocalMotionTarget *) target)->position, &delta);
            } else {
                TranslateCollisionTree(target, &delta, FALSE);
            }
        }

        if (state->flags & MOTION_FLAG_TURN) {
            Quaternion step;
            Quaternion turned;
            AlignedMtx44 mtx;

            QuatSlerp(&step, &state->u.turn.from, &state->u.turn.to, progress);
            NormalizeQuat(&step, &step);
            ConjugateQuatInPlace(&state->u.turn.last);
            QuatMultiply(&turned, &step, &state->u.turn.last);
            state->u.turn.last = step;
            QuatToMtx44(mtx.m, &step);
            if (target == MOTION_TARGET_VIEW) {
                Vec *right = &g_scene->activeView->camera.right;

                RotateVectors(mtx.m, right, right, 3);
            } else if (state->flags & MOTION_FLAG_LOCAL) {
                RotatePoint(&((LocalMotionTarget *) target)->direction,
                            &((LocalMotionTarget *) state->target)->direction, mtx.m);
            } else {
                RotateCollisionTree(target, mtx.m, FALSE);
            }
        }

        if (state->flags & MOTION_FLAG_FOV) {
            f32 fov = progress * (state->u.slide.fovTo - state->u.slide.fovFrom) + state->u.slide.fovFrom;

            if (target == MOTION_TARGET_VIEW) {
                SceneView *view = g_scene->activeView;

                view->fovY = fov;
                UpdateSceneViewProjection(view);
            } else if (state->flags & MOTION_FLAG_LOCAL) {
                ((LocalMotionTarget *) target)->scalar = fov;
            }
        }
    }
}

/**
 * @note Address: 0x80032148
 * @note Size: 0x68
 * @note Match: 100%
 *
 * Starts the motion node `node` scrolling its parent's texture coordinates
 * at `speedU`/`speedV`. Only a parent shape whose unkD is 0 or 1 is
 * scrolled; for any other the target is left NULL.
 */
void InitScrollMotion(Actor *node, f32 speedU, f32 speedV) {
    Actor *parent = node->parent;

    if (parent != NULL) {
        MotionNodeState *state = node->extraData;
        ShapeRecord *shape;

        state->u.scroll.speedU = speedU;
        state->u.scroll.speedV = speedV;
        state->u.scroll.unk1C = 0;
        state->u.scroll.minV = 0;
        state->u.scroll.unk18 = 0;
        state->u.scroll.minU = 0;

        shape = g_scene->shapeTable->entries[parent->shapeIndex].shape;

        if (shape->unkD == 0 || shape->unkD == 1) {
            state->u.scroll.target = shape;
        } else {
            state->u.scroll.target = NULL;
        }
    }
}

/**
 * @note Address: 0x80031FD0
 * @note Size: 0x178
 * @note Match: 97.74% (fuzzy) 30 (objcmp) 30 (rawdiff)
 *
 * Kind 15 of UpdateMotionNode: scrolls the texture coordinates of a shape.
 * Each step shifts every (u, v) pair of the shape's first primitive by the
 * speed times the frame time (in 1024ths), less the multiples of 1024
 * already at the smallest u and v of the last step, keeps those new
 * smallest values in the state and flushes the pairs from the data cache.
 * It repeats that once per primitive the shape has, always on the first
 * one (retail never steps on to the next).
 *
 * NonMatching: register numbering of the primitive count, the primitive
 * and the two shifts.
 */
void UpdateScrollMotion(Actor *node, MotionNodeState *state, f32 dt) {
    ShapeRecord *shape = state->u.scroll.target;

    if (shape != NULL) {
        u16 primitiveCount = shape->primitiveCount;
        s32 i;
        f32 scale = 1024.0f;
        ShapePrimitive *primitive = &shape->firstPrimitive;

        for (i = 0; i < primitiveCount; i++) {
            s32 baseV = state->u.scroll.minV & 0xFFFFFC00;
            s32 baseU = state->u.scroll.minU & 0xFFFFFC00;
            f32 stepU = scale * (state->u.scroll.speedU * dt);
            f32 stepV = scale * (state->u.scroll.speedV * dt);
            s16 *pair = (s16 *) ((u8 *) primitive->vertices + primitive->vertexCount * 0x14);
            u16 count = primitive->uvCount;
            s16 shiftU;
            s16 shiftV;
            s32 k;

            state->u.scroll.minV = 0x7FFF;
            state->u.scroll.minU = 0x7FFF;
            shiftU = (s16) ((s32) stepU - (s16) baseU);
            shiftV = (s16) ((s32) stepV - (s16) baseV);
            for (k = 0; k < count; k++) {
                s16 u = (s16) (pair[0] + shiftU);
                s16 v = (s16) (pair[1] + shiftV);

                if (state->u.scroll.minU > u) {
                    state->u.scroll.minU = u;
                }
                if (state->u.scroll.minV > v) {
                    state->u.scroll.minV = v;
                }
                pair[0] = u;
                pair[1] = v;
                pair += 2;
            }
            DCFlushRange((u8 *) primitive->vertices + primitive->vertexCount * 0x14, primitive->uvCount * 4);
        }
    }
}

/**
 * @note Address: 0x80031CB4
 * @note Size: 0x31C
 * @note Match: 100%
 *
 * Kind 18 of UpdateMotionNode: plays a sequence of frames, each held for
 * its own time, and reports the current frame to the node's parent when
 * that is a type 12 node (frame, next frame and the blend between
 * them are copied into its extraData).
 *
 * Once any pause is over, a finished entry starts the next one: the
 * timer restarts with that entry's duration and its frame is shown; the
 * sequence loops after its last entry, entry 0 counting down `repeatsLeft`.
 * An entry with no duration instead ends the sequence, calling `onFrame`
 * once. While the timer runs, the blend is the eased progress (or `hold`).
 */
void UpdateFrameSequenceMotion(Actor *node, MotionNodeState *state, f32 dt) {
    MotionFrames *seq = &state->u.frames;

    if (seq->count != 0) {
        if (seq->pause > 0.0f) {
            seq->pause -= dt;
        }
        if (!(seq->pause > 0.0f)) {
            if ((state->flags & MOTION_FLAG_DONE) && (seq->index != 0 || seq->repeatsLeft != 0)) {
                if (seq->durations[seq->index] > 0.0f) {
                    if (seq->index == 0 && seq->repeatsLeft > 0) {
                        seq->repeatsLeft--;
                    }
                    state->flags &= ~MOTION_FLAG_DONE;
                    state->time = 0.0f;
                    state->duration = seq->durations[seq->index];
                    seq->frame = seq->frames[seq->index];
                    seq->index = (seq->index + 1) % seq->count;
                    seq->nextFrame = seq->frames[seq->index];
                    seq->armed = 1;
                } else if (seq->armed != 0) {
                    if (seq->onFrame != NULL) {
                        seq->onFrame(seq, seq->onFrameArg);
                    }
                    seq->armed = 0;
                }
            }

            if (seq->hold == 0.0f) {
                if (!(state->flags & MOTION_FLAG_DONE)) {
                    seq->blend = StepMotionProgress(state, dt);
                }
            } else if (!(state->flags & MOTION_FLAG_DONE)) {
                seq->blend = seq->hold;
            }

            if ((s32) node->parent->type == ACTOR_TYPE_ANIM_BLEND) {
                AnimBlendState *shown = node->parent->extraData;

                shown->fromShape = seq->frame;
                shown->toShape = seq->nextFrame;
                shown->weight = seq->blend;
            }
        }
    }
}

/**
 * @note Address: 0x80031B24
 * @note Size: 0x190
 * @note Match: 100%
 *
 * Kind 23 of UpdateMotionNode: scrolls the texture coordinates of every
 * shape under the state's target, like UpdateScrollMotion does for one
 * shape. The shift is worked out once, from the speeds, the frame time and
 * the smallest coordinates of the last step (kept in the state); then each
 * child that is enabled, is not a face mesh and has type 3 has every
 * primitive of its shape shifted and flushed from the data cache.

 */
void UpdateTreeScrollMotion(Actor *node, MotionNodeState *state, f32 dt) {
    Actor *target = (Actor *) state->target;

    if (target != NULL) {
        f32 scale = 1024.0f;
        f32 stepU = scale * (state->u.scroll.speedU * dt);
        f32 stepV = scale * (state->u.scroll.speedV * dt);
        ShapeTable *shapes = g_scene->shapeTable;
        s16 baseU = (s16) (state->u.scroll.minU & 0xFFFFFC00);
        s16 baseV = (s16) (state->u.scroll.minV & 0xFFFFFC00);
        s16 shiftU;
        s16 shiftV;
        Actor *child;

        state->u.scroll.minV = 0x7FFF;
        state->u.scroll.minU = 0x7FFF;
        shiftU = (s16) ((s32) stepU - baseU);
        shiftV = (s16) ((s32) stepV - baseV);
        /* Not computation: this empty test of dt is the statement shape that gives
         * MWCC retail's register allocation for this function. */
        if (dt && dt) {
        }

        for (child = target->child; child != NULL; child = child->next) {
            if (!(child->flags & (ACTOR_FLAG_DISABLED | ACTOR_FLAG_FACE | 0x40)) && child->type == ACTOR_TYPE_CODED) {
                ShapeRecord *shape = shapes->entries[child->shapeIndex].shape;
                ShapePrimitive *primitive = &shape->firstPrimitive;
                s32 i;

                for (i = 0; i < shape->primitiveCount; i++) {
                    s16 *pair = (s16 *) ((u8 *) primitive->vertices + primitive->vertexCount * 0x14);
                    u16 count = primitive->uvCount;
                    s32 k;

                    for (k = 0; k < count; k++) {
                        s16 u = (s16) (pair[0] + shiftU);
                        s16 v = (s16) (pair[1] + shiftV);

                        if (state->u.scroll.minU > u) {
                            state->u.scroll.minU = u;
                        }
                        if (state->u.scroll.minV > v) {
                            state->u.scroll.minV = v;
                        }
                        pair[0] = u;
                        pair[1] = v;
                        pair += 2;
                    }
                    DCFlushRange((u8 *) primitive->vertices + primitive->vertexCount * 0x14, primitive->uvCount * 4);
                    primitive = (ShapePrimitive *) ((u8 *) primitive + primitive->size);
                }
            }
        }
    }
}

/**
 * @note Address: 0x80031980
 * @note Size: 0x1A4
 * @note Match: 99.52% (fuzzy) 10 (objcmp) 10 (rawdiff)
 *
 * Shifts the texture coordinates of every shape under the target of the
 * scroll motion held by `motionNode` (the same children UpdateTreeScrollMotion
 * scrolls) by a random amount: up to `rangeU` of a texture along u and up to
 * `rangeV` along v, drawn afresh for each primitive. The smallest new
 * coordinates are kept in the state, and the changed pairs flushed.
 *
 * NonMatching: register numbering only (and the shared .sdata2 pool).
 */
void ScatterTreeTextureOffsets(Actor *motionNode, f32 rangeU, f32 rangeV) {
    MotionNodeState *state = (MotionNodeState *) motionNode->extraData;
    Actor *target = (Actor *) state->target;

    if (target != NULL) {
        ShapeTable *shapes = g_scene->shapeTable;
        Actor *child = target->child;

        for (; child != NULL; child = child->next) {
            if (!(child->flags & (ACTOR_FLAG_DISABLED | ACTOR_FLAG_FACE | 0x40)) && child->type == ACTOR_TYPE_CODED) {
                ShapeRecord *shape = shapes->entries[child->shapeIndex].shape;
                ShapePrimitive *primitive = &shape->firstPrimitive;
                f32 scale = 1024.0f;
                s32 i;

                for (i = 0; i < shape->primitiveCount; i++) {
                    s16 *pair = (s16 *) ((u8 *) primitive->vertices + primitive->vertexCount * 0x14);
                    u16 count = primitive->uvCount;
                    s16 shiftU = (s16) (scale * (rangeU * MTRandomFloat()));
                    f32 shiftVValue = rangeV * MTRandomFloat();
                    s32 k;

                    state->u.scroll.minV = 0x7FFF;
                    state->u.scroll.minU = 0x7FFF;
                    for (k = 0; k < count; k++) {
                        s16 u = (s16) (pair[0] + shiftU);
                        s16 v = (s16) (pair[1] + (s16) (scale * shiftVValue));

                        if (state->u.scroll.minU > u) {
                            state->u.scroll.minU = u;
                        }
                        if (state->u.scroll.minV > v) {
                            state->u.scroll.minV = v;
                        }
                        pair[0] = u;
                        pair[1] = v;
                        pair += 2;
                    }
                    DCFlushRange((u8 *) primitive->vertices + primitive->vertexCount * 0x14, count * 4);
                    primitive = (ShapePrimitive *) ((u8 *) primitive + primitive->size);
                }
            }
        }
    }
}

/**
 * @note Address: 0x80030A40
 * @note Size: 0xF40
 * @note Match: 93.42% (fuzzy) 514 (objcmp) 514 (rawdiff)
 *
 * How fast a texture-scrolling surface carries a point: `link` is the scroll
 * surface motion (kind 24) of a node whose model has a scrolling texture, `quadIndex`
 * the quad of the model's face stream under the point. The model is the
 * render slot `node`'s own plus `link->u.scrollSurface.slotOffset`; its first quad is
 * split into the triangles (0, 1, 3) and (2, 3, 1) and the one `pos` is over
 * (its x and z) picked. At each of that triangle's corners the way position
 * changes with the texture coordinate u and with v is worked out from the
 * corner's edges to its two neighbours on the quad (not the triangle's other
 * corners), and weighted by the barycentric coordinates of `pos` these give
 * the surface's tangent for u and for v at `pos`; `out` is the u one times
 * `link->u.scrollSurface.scrollU` plus the v one times `link->u.scrollSurface.scrollV`. In the first
 * triangle, when corners 1 and 2 share a texture coordinate, corner 1 takes
 * the edge from 2 to 3 in place of its edge to 2.
 *
 * NonMatching: retail's edge tests use ps_abs; the __fabsf intrinsic emits fabs
 * instead. The project's asm fabsf (fabsf.h) does give ps_abs, but MWCC never
 * lets a register variable read by an asm block share a register with
 * another such variable, so every edge's dt takes its own register, the
 * function runs out of floating-point registers and spills (79.97% with it).
 * The rest is register numbering, which follows the declaration order of the
 * scalars above. No MWCC version from 1.0 to 3.0a5.2 emits ps_abs for
 * __fabsf or a C absolute value. An asm abs pins each inlined instance's
 * input to its own callee-saved register (f16, f17, ...), however it is
 * written: in place, with a separate result, directly in the edge helpers,
 * or on the expression without a dt local. Retail feeds every ps_abs from a
 * volatile register. Respelling the slot lookup (signed or unsigned, direct
 * table index) or the quad pointer does not change the code.
 */
s32 GetScrollSurfaceVelocity(Actor *node, MotionNodeState *link, Vec *pos, s32 quadIndex, Vec *out) {
    Actor *model = ActorInSlot(node->renderSlot + link->u.scrollSurface.slotOffset);
    ShapeRecord *shape;
    ShapePrimitive *prim;
    u8 *vertices;
    s16 (*uvs)[2];
    u16 *stream;
    ScrollQuad *quads;
    ScrollQuad *quad;
    Vec *p0;
    Vec *p1;
    Vec *p2;
    Vec *p3;
    s16 *uv3;
    s16 *uv1;
    s16 *uv2;
    Vec tmp;
    Vec uTan0;
    Vec vTan0;
    Vec uTan1;
    Vec vTan1;
    Vec uTan2;
    Vec vTan2;
    f32 bx;
    f32 pz;
    f32 w2;
    f32 px;
    f32 w1;
    f32 az;
    f32 ax;
    f32 bz;
    f32 det;
    s16 *uv0;
    f32 w0;
    f32 inv;

    if (model != NULL) {
        shape = g_scene->shapeTable->entries[model->shapeIndex].shape;
        prim = &shape->firstPrimitive;
        SetGQR6(PSVEC_GQR_S16(10));
        vertices = (u8 *) prim->vertices;
        uvs = (s16(*)[2]) (vertices + prim->vertexCount * 0x14);
        stream = (u16 *) ((u8 *) uvs + prim->uvCount * 4);
        quads = (ScrollQuad *) ((u8 *) (stream + 2) + stream[0] * 0x18);
        if (quadIndex < stream[1]) {
            quad = &quads[quadIndex];
            p0 = (Vec *) (vertices + quad->vertex0 * 0x14);
            p1 = (Vec *) (vertices + quad->vertex1 * 0x14);
            p2 = (Vec *) (vertices + quad->vertex2 * 0x14);
            p3 = (Vec *) (vertices + quad->vertex3 * 0x14);
            uv1 = uvs[quad->uv1];
            uv0 = uvs[quad->uv0];
            uv3 = uvs[quad->uv3];
            uv2 = uvs[quad->uv2];

            ax = p1->x - p0->x;
            az = p1->z - p0->z;
            bx = p3->x - p0->x;
            bz = p3->z - p0->z;
            det = az * bx - ax * bz;
            if (!(det < 1e-05f)) {
                inv = 1.0f / det;
                pz = pos->z - p0->z;
                px = pos->x - p0->x;
                w2 = inv * (az * px - ax * pz);
                w1 = inv * (pz * bx - px * bz);
                w0 = 1.0f - (w1 + w2);
                if (!(w1 < 0.0f || w1 > 1.0f || w2 < 0.0f || w2 > 1.0f || w0 < 0.0f || w0 > 1.0f)) {
                    goto firstTriangle;
                }
            }
            /* else it must be inside (p2, p1, p3), the quad's other half */
            ax = p3->x - p2->x;
            az = p3->z - p2->z;
            bx = p1->x - p2->x;
            bz = p1->z - p2->z;
            det = az * bx - ax * bz;
            if (det < 1e-05f) {
                return 0;
            }
            inv = 1.0f / det;
            pz = pos->z - p2->z;
            px = pos->x - p2->x;
            w2 = inv * (az * px - ax * pz);
            w1 = inv * (pz * bx - px * bz);
            w0 = 1.0f - (w1 + w2);
            if (w1 < 0.0f || w1 > 1.0f || w2 < 0.0f || w2 > 1.0f || w0 < 0.0f || w0 > 1.0f) {
                return 0;
            }
            CornerTangents(&uTan0, &vTan0, &tmp, p2, uv2, p1, uv1, p3, uv3);
            CornerTangents(&uTan1, &vTan1, &tmp, p3, uv3, p0, uv0, p2, uv2);
            CornerTangents(&uTan2, &vTan2, &tmp, p1, uv1, p2, uv2, p0, uv0);
            goto combine;

firstTriangle:
            /* pos is inside (p0, p3, p1) */
            CornerTangents(&uTan0, &vTan0, &tmp, p0, uv0, p3, uv3, p1, uv1);
            if (uv1[0] == uv2[0] && uv1[1] == uv2[1]) {
                /* p1 and p2 share a texture coordinate: take p1's edge along
                 * the seam from p2 to p3 instead. */
                SetEdgeRate(&uTan1, p2, UvU(uv2), p3, UvU(uv3));
                AddEdgeRate(&uTan1, &tmp, p1, UvU(uv1), p0, UvU(uv0));
                SetEdgeRate(&vTan1, p1, UvV(uv1), p0, UvV(uv0));
                AddEdgeRate(&vTan1, &tmp, p2, UvV(uv2), p3, UvV(uv3));
            } else {
                CornerTangents(&uTan1, &vTan1, &tmp, p1, uv1, p2, uv2, p0, uv0);
            }
            CornerTangents(&uTan2, &vTan2, &tmp, p3, uv3, p0, uv0, p2, uv2);

combine:
            ScaleVec(out, &uTan0, w0);
            ScaleVec(&tmp, &vTan0, w0);
            ScaleAddVec(&tmp, &vTan1, w1, &tmp);
            ScaleAddVec(out, &uTan1, w1, out);
            ScaleAddVec(out, &uTan2, w2, out);
            ScaleAddVec(&tmp, &vTan2, w2, &tmp);
            ScaleVec(out, out, link->u.scrollSurface.scrollU);
            ScaleAddVec(out, &tmp, link->u.scrollSurface.scrollV, out);
            return 1;
        }
    }
    return 0;
}

/**
 * @note Address: 0x80030964
 * @note Size: 0xDC
 * @note Match: 100%
 *
 * Sets up kind 30 of UpdateMotionNode (a texture-matrix rotation) on
 * `state`: the texture is the one `node`'s shape uses, the item is
 * `entry` of it, the matrix to turn is that item's current one, the angle
 * starts at zero and the rate is `degreesPerSecond` in radians.
 */
void InitUvRotateMotion(MotionNodeState *state, Actor *node, s32 entry, f32 degreesPerSecond) {
    DrawItemList *texture = GetTextureCacheSlot(g_renderState.texBindingCache, g_scene->shapeTable->entries[node->shapeIndex].shape->firstPrimitive.textureId);

    state->u.uv.texture = texture;
    state->u.uv.entry = entry;
    state->u.uv.m[0] = texture->items[entry].unk18;
    state->u.uv.m[1] = texture->items[entry].unk1C;
    state->u.uv.m[2] = texture->items[entry].unk20;
    state->u.uv.m[3] = texture->items[entry].unk24;
    state->u.uv.angle = 0.0f;
    state->u.uv.rate = PI_F * degreesPerSecond / 180.0f;
}

/**
 * @note Address: 0x8002F8D8
 * @note Size: 0x108C
 * @note Match: 99.47% (fuzzy) 30 (objcmp) 30 (rawdiff)
 *
 * The per-frame callback of scripted-motion nodes (type 8, entry 7 of
 * the table TickCollisionTreeSiblings dispatches through): the state's kind picks the
 * motion that steps by the frame time (dt) and moves the
 * state's target, or the parent node for kinds that drive it.
 *
 * Kind 0 plays position and rotation tracks (the position's y and z swap
 * places, and the rotation matrix's rows become the target's basis; a target of MOTION_TARGET_VIEW is the scene's
 * active camera instead); 3 blends the camera's field of view between two
 * ticks; 4 sways a parent render slot's vertical offset on a sine;
 * 5 slides and 6 turns by the eased progress' step, on the parent tree or
 * on a local target; 22 spins about an axis; 8 places the parent's basis
 * on a triangle of its own vertices; 9 and 11 put the target at a point
 * in the parent's frame; 14 plays a curve of position and angles; 19
 * starts the next entry of a sequence; 30 turns a texture matrix. Kinds
 * 1, 15-18, 20, 21, 23, 26, 27 and 29 are stepped by their own updaters,
 * and any other kind does nothing.
 *
 * NonMatching: register numbering in kind 0's rotation clamp, kind 3's
 * tick test and kinds 8 and 30, and the frame matrices of kinds 9 and 11,
 * which share one helper where retail has two copies. Its jump table is
 * this unit's own .data.
 */
s32 UpdateMotionNode(Scene *scene, Actor *node) {
    MotionNodeState *state = (MotionNodeState *) node->extraData;

    switch (state->kind) {
    case MOTION_KIND_TRANSITION:
        UpdateTransitionMotion(node, state, scene->frameDt);
        break;
    case MOTION_KIND_TRACKS: {
        f32 dt = scene->frameDt;
        u32 tick;
        Actor *target = (Actor *) state->target;

        if (target != NULL) {
            u32 last;
            Mtx44 mtx;
            Quaternion rot;
            Vec pos;

            state->time += dt;
            tick = (s32) (MOTION_TICKS_PER_SECOND * state->time);

            if (state->u.tracks.pos.keys != NULL) {
                last = GetVecTrackLastFrame(&state->u.tracks.pos);

                EvaluateVecTrack(&pos, &state->u.tracks.pos, tick > last ? last : tick);
                if (target == MOTION_TARGET_VIEW) {
                    Vec *eye = &g_scene->activeView->camera.eye;

                    eye->x = pos.x;
                    eye->y = pos.z;
                    eye->z = pos.y;
                } else {
                    target->pos.x = pos.x;
                    target->pos.y = pos.z;
                    target->pos.z = pos.y;
                }
            }

            if (state->u.tracks.rot.keys != NULL) {
                last = GetQuatTrackLastFrame(&state->u.tracks);

                tick = tick > last ? last : tick;
                EvaluateQuatTrack(&rot, &state->u.tracks, tick);
                QuatToMtx44(mtx, &rot);
                if (target == MOTION_TARGET_VIEW) {
                    SceneCamera *camera = &g_scene->activeView->camera;

                    camera->right.x = mtx[0][0];
                    camera->right.y = mtx[2][0];
                    camera->right.z = mtx[1][0];
                    camera->up.x = mtx[0][1];
                    camera->up.y = mtx[2][1];
                    camera->up.z = mtx[1][1];
                    camera->forward.x = -mtx[0][2];
                    camera->forward.y = -mtx[2][2];
                    camera->forward.z = -mtx[1][2];
                } else {
                    target->basisRow0.x = mtx[0][0];
                    target->basisRow0.y = mtx[2][0];
                    target->basisRow0.z = mtx[1][0];
                    target->basisRow1.x = mtx[0][1];
                    target->basisRow1.y = mtx[2][1];
                    target->basisRow1.z = mtx[1][1];
                    target->basisRow2.x = -mtx[0][2];
                    target->basisRow2.y = -mtx[2][2];
                    target->basisRow2.z = -mtx[1][2];
                    target->flags |= ACTOR_FLAG_ROTATED;
                }
            }
        }
        break;
    }
    case MOTION_KIND_FOV: {
        f32 dt = scene->frameDt;
        void *target = state->target;

        if (target != NULL) {
            u32 tick;

            state->time += dt;
            tick = (s32) (MOTION_TICKS_PER_SECOND * state->time);

            if (target == MOTION_TARGET_VIEW && tick >= state->u.fov.startTick) {
                SceneView *view = g_scene->activeView;
                f32 fov;

                if (tick < state->u.fov.endTick) {
                    f32 t = (f32) (tick - state->u.fov.startTick) / (f32) (state->u.fov.endTick - state->u.fov.startTick);

                    fov = state->u.fov.from * (1.0f - t) + state->u.fov.to * t;
                } else {
                    fov = state->u.fov.to;
                }
                if (view->fovY != fov) {
                    view->fovY = fov;
                    UpdateSceneViewProjection(view);
                }
            }
        }
        break;
    }
    case MOTION_KIND_SWAY: {
        f32 dt = scene->frameDt;
        RenderSlotExtraData *slot;
        Actor *parent = node->parent;

        if (parent != NULL) {
            slot = (RenderSlotExtraData *) parent->extraData;
            if (slot != NULL) {
                s32 turns;

                state->u.sway.phase = dt * state->u.sway.rate + state->u.sway.phase;
                turns = (s32) (state->u.sway.phase / (2.0f * PI_F));
                if (abs(turns) >= 1) {
                    state->u.sway.phase = state->u.sway.phase - (2.0f * PI_F) * (f32) turns;
                }
                state->u.sway.offset = state->u.sway.amplitude * SinPoly(state->u.sway.phase);
                if (parent->subtype == 6) {
                    slot->verticalOffset = state->u.sway.offset;
                } else {
                    slot->verticalOffset = state->u.sway.offset + state->u.sway.base;
                }
            }
        }
        break;
    }
    case MOTION_KIND_SLIDE: {
        f32 dt = scene->frameDt;

        if (node->parent != NULL && MOTION_IS_RUNNING(state)) {
            f32 progress = StepMotionProgress(state, dt);
            Vec next;
            Vec delta;

            LerpVec3(&next, &state->u.slide.from, &state->u.slide.to, progress);
            SubVec(&delta, &next, &state->u.slide.current);
            state->u.slide.current = next;
            if (state->flags & MOTION_FLAG_LOCAL) {
                AddVecInPlace(&((LocalMotionTarget *) state->target)->position, &delta);
            } else {
                TranslateCollisionTree(node->parent, &delta, FALSE);
            }
        }
        break;
    }
    case MOTION_KIND_TURN: {
        f32 dt = scene->frameDt;

        if (node->parent != NULL && MOTION_IS_RUNNING(state)) {
            f32 progress = StepMotionProgress(state, dt);
            Quaternion turned;
            Quaternion step;
            Mtx44 mtx;

            QuatSlerp(&step, &state->u.turn.from, &state->u.turn.to, progress);
            NormalizeQuat(&step, &step);
            ConjugateQuatInPlace(&state->u.turn.last);
            QuatMultiply(&turned, &step, &state->u.turn.last);
            state->u.turn.last = step;
            QuatToMtx44(mtx, &turned);
            if (state->flags & MOTION_FLAG_LOCAL) {
                Vec *direction = &((LocalMotionTarget *) state->target)->direction;

                RotatePoint(direction, direction, mtx);
            } else {
                RotateCollisionTree(node->parent, mtx, FALSE);
            }
        }
        break;
    }
    case MOTION_KIND_SPIN: {
        f32 dt = scene->frameDt;
        f32 progress = StepMotionProgress(state, dt);
        AxisAngle axisAngle;
        Quaternion quat;
        Mtx44 mtx;

        axisAngle.axis.x = state->u.spin.axis.x;
        axisAngle.axis.y = state->u.spin.axis.y;
        axisAngle.axis.z = state->u.spin.axis.z;
        axisAngle.angle = state->u.spin.angle * progress;
        AxisAngleToQuat(&quat, &axisAngle);
        QuatToMtx44(mtx, &quat);
        if (state->flags & MOTION_FLAG_LOCAL) {
            Vec *direction = &((LocalMotionTarget *) state->target)->direction;

            RotatePoint(direction, direction, mtx);
        } else {
            Actor *parent = node->parent;

            if (parent != NULL) {
                TransformAndNormalizeVectors(mtx, &parent->basisRow0, &parent->basisRow0, 3);
                parent->flags |= ACTOR_FLAG_ROTATED;
            }
        }
        break;
    }
    case MOTION_KIND_SNAP_TO_TRIANGLE: {
        Actor *target = (Actor *) state->target;
        Actor *parent = node->parent;

        if (target != NULL && parent != NULL) {
            Vec corners[3];

            GetAttachPointPositions(parent, 3, state->u.snap.vertices, corners, 0);
            ComputeTriangleNormal(&target->basisRow1, &corners[0], &corners[1], &corners[2]);
            ComputeNormalizedDelta(&target->basisRow0, &corners[0], &corners[2]);
            CrossVec(&target->basisRow0, &target->basisRow1, &target->basisRow2);
            CrossVec(&target->basisRow1, &target->basisRow2, &target->basisRow0);
            target->flags |= ACTOR_FLAG_ROTATED;
            target->pos.x = (1.0f / 3.0f) * (corners[2].x + (corners[0].x + corners[1].x));
            target->pos.y = (1.0f / 3.0f) * (corners[2].y + (corners[0].y + corners[1].y));
            target->pos.z = (1.0f / 3.0f) * (corners[2].z + (corners[0].z + corners[1].z));
        }
        break;
    }
    case MOTION_KIND_PLACE: {
        Actor *target = (Actor *) state->target;
        Actor *parent = node->parent;

        if (target != NULL && parent != NULL) {
            f32 frame[16];

            BuildNodeFrame(frame, parent);
            TransformPoint(&target->pos, &state->u.place.point, frame);
        }
        break;
    }
    case MOTION_KIND_PLACE_ROTATED: {
        Actor *target = (Actor *) state->target;
        Actor *parent = node->parent;

        if (target != NULL && parent != NULL) {
            f32 frame[16];

            BuildNodeFrame(frame, parent);
            if (state->flags & MOTION_FLAG_LOCAL) {
                LocalMotionTarget *local = (LocalMotionTarget *) target;

                switch (local->kind) {
                case 2:
                    break;
                case 1:
                    TransformPoint(&local->position, &state->u.place.point, frame);
                    break;
                case 3:
                    RotatePoint(&local->direction, &state->u.place.localDirection, frame);
                    break;
                }
            } else {
                TransformPoint(&target->pos, &state->u.place.point, frame);
                RotateVectors(frame, &target->basisRow0, &state->u.place.direction, 3);
                target->flags |= ACTOR_FLAG_ROTATED;
            }
        }
        break;
    }
    case MOTION_KIND_CURVE: {
        f32 dt = scene->frameDt;
        Actor *target = (Actor *) state->target;

        if (target != NULL) {
            f32 frame;

            state->time += dt;
            frame = 30.0f * state->time;
            if (state->u.curve.keyCount > 0 && state->u.curve.keys != NULL) {
                f32 values[6];
                Mtx44 mtx;

                if (frame > (f32) state->u.curve.lastFrame) {
                    frame = (f32) state->u.curve.lastFrame;
                }
                EvaluateCurveChannel(&state->u.curve, 6, values, frame);
                RotZXYToMtx44(mtx, PI_F * values[4] / 180.0f, PI_F * values[3] / 180.0f, PI_F * values[5] / 180.0f);
                if (target == MOTION_TARGET_VIEW) {
                    SceneCamera *camera = &g_scene->activeView->camera;

                    camera->eye.x = values[0];
                    camera->eye.y = values[1];
                    camera->eye.z = values[2];
                    camera->right.x = mtx[0][0];
                    camera->right.y = mtx[0][1];
                    camera->right.z = mtx[0][2];
                    camera->up.x = mtx[1][0];
                    camera->up.y = mtx[1][1];
                    camera->up.z = mtx[1][2];
                    camera->forward.x = mtx[2][0];
                    camera->forward.y = mtx[2][1];
                    camera->forward.z = mtx[2][2];
                } else {
                    target->pos.x = values[0];
                    target->pos.y = values[1];
                    target->pos.z = values[2];
                    target->basisRow0.x = mtx[0][0];
                    target->basisRow0.y = mtx[0][1];
                    target->basisRow0.z = mtx[0][2];
                    target->basisRow1.x = mtx[1][0];
                    target->basisRow1.y = mtx[1][1];
                    target->basisRow1.z = mtx[1][2];
                    target->basisRow2.x = mtx[2][0];
                    target->basisRow2.y = mtx[2][1];
                    target->basisRow2.z = mtx[2][2];
                    target->flags |= ACTOR_FLAG_ROTATED;
                }
            }
        }
        break;
    }
    case MOTION_KIND_SCROLL:
        UpdateScrollMotion(node, state, scene->frameDt);
        break;
    case MOTION_KIND_FRAMES:
        UpdateFrameSequenceMotion(node, state, scene->frameDt);
        break;
    case MOTION_KIND_SEQUENCE: {
        MotionSequence *seq = &state->u.sequence;

        if (seq->count != 0 && (state->flags & MOTION_FLAG_DONE) && (seq->index != 0 || seq->repeatsLeft != 0)
            && seq->durations[seq->index] > 0.0f) {
            if (seq->index == 0 && seq->repeatsLeft > 0) {
                seq->repeatsLeft--;
            }
            state->flags &= ~MOTION_FLAG_DONE;
            state->time = 0.0f;
            state->duration = seq->durations[seq->index];
            seq->index = (seq->index + 1) % seq->count;
        }
        break;
    }
    case MOTION_KIND_KEYFRAME_TIMER:
        StepKeyframeTimerMotion(node, state, scene->frameDt);
        break;
    case MOTION_KIND_TEXTURE_KEYFRAMES:
        StepTextureKeyframeMotion(node, state, scene->frameDt);
        break;
    case MOTION_KIND_YAW_SPIN:
        UpdateYawSpinMotion(node, state, scene->frameDt);
        break;
    case MOTION_KIND_MATRIX_SPIN:
        UpdateMatrixSpinMotion(node, state, scene->frameDt);
        break;
    case MOTION_KIND_TREE_SCROLL:
        UpdateTreeScrollMotion(node, state, scene->frameDt);
        break;
    case MOTION_KIND_CALLBACK:
        InvokeOptionalFieldCallback(node, state, scene->frameDt);
        break;
    case MOTION_KIND_FADE:
        UpdateFadeMotion(node, state, scene->frameDt);
        break;
    case MOTION_KIND_FOLLOW:
        UpdateFollowMotion(node, state, scene->frameDt);
        break;
    case MOTION_KIND_UV_ROTATE: {
        f32 dt = scene->frameDt;
        if (state->u.uv.texture != NULL) {
            f32 cosA;
            f32 sinA;
            DrawItemRecord *entry;

            SinCosPoly(&sinA, &cosA, state->u.uv.angle);
            entry = &state->u.uv.texture->items[state->u.uv.entry];
            entry->unk18 = state->u.uv.m[0] * cosA + state->u.uv.m[1] * sinA;
            entry->unk1C = -state->u.uv.m[0] * sinA + state->u.uv.m[1] * cosA;
            entry->unk20 = state->u.uv.m[2] * cosA + state->u.uv.m[3] * sinA;
            entry->unk24 = -state->u.uv.m[2] * sinA + state->u.uv.m[3] * cosA;
            state->u.uv.angle = state->u.uv.rate * dt + state->u.uv.angle;
            if (state->u.uv.angle > (2.0f * PI_F)) {
                state->u.uv.angle -= (2.0f * PI_F);
            } else if (state->u.uv.angle < -(2.0f * PI_F)) {
                state->u.uv.angle += (2.0f * PI_F);
            }
        }
        break;
    }
    }
    return 0;
}
