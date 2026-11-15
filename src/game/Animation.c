#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stdlib.h>

#include "game/AlignedMtx44.h"
#include "game/ModelActorMode.h"
#include "game/ActorTreeOps.h"
#include "game/TrigPoly.h"
#include "game/CurveChannel.h"
#include "game/CurveTracks.h"
#include "game/MathConstants.h"
#include "game/NormalizeVec2InPlace.h"
#include "game/AnimationNodeState.h"
#include "game/UpdateCallbackAnimation.h"
#include "game/Animation.h"
#include "game/AnimationNodeOps.h"
#include "game/SpinAnimation.h"
#include "game/FollowAnimation.h"
#include "game/KeroAssert.h"
#include "game/PsVec.h"
#include "game/Quat.h"
#include "game/CameraMatrices.h"
#include "game/ModelExtraData.h"
#include "game/Mtx44.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"
#include "game/Vec3Math.h"
#include "game/ShapeSkinning.h"
#include <dolphin/os/OSCache.h>
#include "game/RenderPipelineState.h"
#include "game/PortHooks.h"

/* Animation time is counted in 4800ths of a second. */
#define ANIMATION_TICKS_PER_SECOND 4800.0f
#include "game/Actor.h"
#include "game/DrawItemList.h"
#include "game/TexCacheEntries.h"
#include "game/ShapeRecord.h"
#include "game/DolphinRuntimeState.h"
#include "game/RandomAndFloatSplitUtils.h"
#include "game/AnimBlendState.h"
#include "game/ActorShape.h"
#include "game/fabsf.h"

/* Whether a timed motion still has anything to do. */
#define ANIMATION_IS_RUNNING(state) ((state)->time < (state)->duration || ((state)->flags & ANIMATION_FLAG_LOOP))

/* Steps the shared timer by dt: a motion that is not looping stops at its
 * duration and is flagged done, one that is looping runs on and wraps at
 * twice the duration. Returns how far along it is, eased by its curve. */
static inline f32 StepAnimationProgress(AnimationNodeState *state, f32 dt) {
    f32 progress;

    state->time += dt;
    if (state->time > state->duration) {
        if (!(state->flags & ANIMATION_FLAG_LOOP)) {
            state->time = state->duration;
            state->flags |= ANIMATION_FLAG_DONE;
        } else {
            f32 wrap = 2.0f * state->duration;
            if (state->time >= wrap) {
                state->time -= wrap;
            }
        }
    }

    if (fabsf(state->duration) > kFloatEpsilon) {
        progress = state->time / state->duration;
    } else {
        progress = 0.0f;
    }

    switch (state->easing) {
    default:
    case ANIMATION_EASING_LINEAR:
        if (progress > 1.0f) {
            progress = 2.0f - progress;
        }
        break;
    case ANIMATION_EASING_SMOOTHSTEP:
        if (progress > 1.0f) {
            progress = 2.0f - progress;
        }
        progress = (3.0f - 2.0f * progress) * (progress * progress);
        break;
    case ANIMATION_EASING_EASE_OUT:
        progress = SinPoly(PI_F * progress / 2.0f);
        break;
    case ANIMATION_EASING_EASE_IN:
        progress = 1.0f - CosPoly(PI_F * progress / 2.0f);
        break;
    }
    return progress;
}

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
    m[0] = node->rot[0].x;
    m[1] = node->rot[0].y;
    m[2] = node->rot[0].z;
    m[3] = 0.0f;
    m[4] = node->rot[1].x;
    m[5] = node->rot[1].y;
    m[6] = node->rot[1].z;
    m[7] = 0.0f;
    m[8] = node->rot[2].x;
    m[9] = node->rot[2].y;
    m[10] = node->rot[2].z;
    m[11] = 0.0f;
    m[12] = node->pos.x;
    m[13] = node->pos.y;
    m[14] = node->pos.z;
    m[15] = 1.0f;
}

/* How position changes with texture coordinate `comp` (0 for u, 1 for v;
 * 1024 = 1.0) along the edge from (from, uvFrom) to (to, uvTo): the
 * position difference over the coordinate difference, or nothing for an
 * edge whose coordinate does not change. SetEdgeRate stores it in `rate`;
 * AddEdgeRate adds it, working in `tmp`.
 * Asm: the coordinate difference and its magnitude (ps_abs) in one block. */
static inline void SetEdgeRate(Vec *rate, Vec *from, s16 *uvFrom, Vec *to, s16 *uvTo, s32 comp) {
    register s16 *pTo = &uvTo[comp];
    register s16 *pFrom = &uvFrom[comp];
    register f32 dt;
    register f32 mag;
#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l    dt, 0(pTo), 1, 6
        psq_l    mag, 0(pFrom), 1, 6
        fsubs    dt, dt, mag
        ps_abs   mag, dt
    }
#else // clang-format on
    dt = (f32) (*pTo - *pFrom) * (1.0f / 1024.0f);
    mag = __builtin_fabsf(dt);
#endif
    if (mag > 1e-05f) {
        SubScaleVec(rate, to, from, 1.0f / dt);
    } else {
        rate->x = rate->y = rate->z = 0.0f;
    }
}

static inline void AddEdgeRate(Vec *rate, Vec *tmp, Vec *from, s16 *uvFrom, Vec *to, s16 *uvTo, s32 comp) {
    register s16 *pTo = &uvTo[comp];
    register s16 *pFrom = &uvFrom[comp];
    register f32 dt;
    register f32 mag;
#ifdef __MWERKS__ // clang-format off
    asm {
        psq_l    dt, 0(pTo), 1, 6
        psq_l    mag, 0(pFrom), 1, 6
        fsubs    dt, dt, mag
        ps_abs   mag, dt
    }
#else // clang-format on
    dt = (f32) (*pTo - *pFrom) * (1.0f / 1024.0f);
    mag = __builtin_fabsf(dt);
#endif
    if (mag > 1e-05f) {
        SubScaleVec(tmp, to, from, 1.0f / dt);
        AddVecInPlace(rate, tmp);
    }
}

/* The u and v tangents of the surface at the quad corner (p, uv), from its
 * edges to its two neighbors on the quad, (pa, uva) and (pb, uvb). */
#define CornerTangents(uTan, vTan, tmp, p, uv, pa, uva, pb, uvb) \
    SetEdgeRate(uTan, p, uv, pa, uva, 0); \
    AddEdgeRate(uTan, tmp, p, uv, pb, uvb, 0); \
    SetEdgeRate(vTan, p, uv, pb, uvb, 1); \
    AddEdgeRate(vTan, tmp, p, uv, pa, uva, 1)

/**
 * @note Address: 0x8003254C
 * @note Size: 0x140
 *
 * The out-of-line copy of StepAnimationProgress the motion updaters after it
 * call (UpdateAnimationNode inlines its own): steps the state's timer by `dt`
 * and returns how far along the motion is, eased by its curve.
 */
f32 AdvanceAnimationProgress(AnimationNodeState *state, f32 dt) {
    return StepAnimationProgress(state, dt);
}

/**
 * @note Address: 0x800321B0
 * @note Size: 0x39C
 *
 * The ANIMATION_KIND_TRANSITION case of UpdateAnimationNode: a transition that
 * moves the target (a node, the scene's active camera, or a local target) by
 * any combination of a slide (like ANIMATION_KIND_SLIDE), a turn (like
 * ANIMATION_KIND_TURN) and a change of field of view, all by the same eased
 * progress of the shared timer. Which of them run is set by the low three flag
 * bits.
 *
 * The turn's step from the last orientation is worked out but not used: the
 * matrix applied is built from the new orientation itself.
 */
void UpdateTransitionAnimation(Actor *node, AnimationNodeState *state, f32 dt) {
    Actor *target = state->target;

    if (target != NULL && ANIMATION_IS_RUNNING(state)) {
        f32 progress = StepAnimationProgress(state, dt);

        if (state->flags & ANIMATION_FLAG_SLIDE) {
            Vec delta;
            Vec next;

            LerpVec3(&next, &state->u.slide.from, &state->u.slide.to, progress);
            SubVec(&delta, &next, &state->u.slide.current);
            state->u.slide.current = next;
            if (target == ANIMATION_TARGET_VIEW) {
                AddVecInPlace(&g_scene->activeView->camera.eye, &delta);
            } else if (state->flags & ANIMATION_FLAG_LOCAL) {
                AddVecInPlace(&((LocalAnimationTarget *) target)->position, &delta);
            } else {
                TranslateCollisionTree(target, &delta, FALSE);
            }
        }

        if (state->flags & ANIMATION_FLAG_TURN) {
            Quaternion step;
            Quaternion turned;
            AlignedMtx44 mtx;

            QuatSlerp(&step, &state->u.turn.from, &state->u.turn.to, progress);
            NormalizeQuat(&step, &step);
            ConjugateQuatInPlace(&state->u.turn.last);
            QuatMultiply(&turned, &step, &state->u.turn.last);
            state->u.turn.last = step;
            QuatToMtx44(mtx.m, &step);
            if (target == ANIMATION_TARGET_VIEW) {
                Vec *right = &g_scene->activeView->camera.right;

                RotateVectors(mtx.m, right, right, 3);
            } else if (state->flags & ANIMATION_FLAG_LOCAL) {
                RotatePoint(&((LocalAnimationTarget *) target)->direction,
                            &((LocalAnimationTarget *) state->target)->direction, mtx.m);
            } else {
                RotateCollisionTree(target, mtx.m, FALSE);
            }
        }

        if (state->flags & ANIMATION_FLAG_FOV) {
            f32 fov = progress * (state->u.slide.fovTo - state->u.slide.fovFrom) + state->u.slide.fovFrom;

            if (target == ANIMATION_TARGET_VIEW) {
                SceneView *view = g_scene->activeView;

                view->fovY = fov;
                UpdateSceneViewProjection(view);
            } else if (state->flags & ANIMATION_FLAG_LOCAL) {
                ((LocalAnimationTarget *) target)->scalar = fov;
            }
        }
    }
}

/**
 * @note Address: 0x80032148
 * @note Size: 0x68
 *
 * Starts the animation node `node` scrolling its parent's texture coordinates
 * at `speedU`/`speedV`. Only a parent shape whose `kind` is 0 or 1 is
 * scrolled; for any other the target is left NULL.
 */
void InitScrollAnimation(Actor *node, f32 speedU, f32 speedV) {
    Actor *parent = node->parent;

    if (parent != NULL) {
        AnimationNodeState *state = node->extraData;
        ShapeRecord *shape;

        state->u.scroll.speedU = speedU;
        state->u.scroll.speedV = speedV;
        state->u.scroll.unused1C = 0;
        state->u.scroll.minV = 0;
        state->u.scroll.unused18 = 0;
        state->u.scroll.minU = 0;

        shape = GetActorShape(parent);

        if (shape->kind == 0 || shape->kind == 1) {
            state->u.scroll.target = shape;
        } else {
            state->u.scroll.target = NULL;
        }
    }
}

/**
 * @note Address: 0x80031FD0
 * @note Size: 0x178
 *
 * The ANIMATION_KIND_SCROLL case of UpdateAnimationNode: scrolls the texture
 * coordinates of a shape. Each step shifts every (u, v) pair of the shape's
 * first primitive by the speed times the frame time (in 1024ths), less the
 * multiples of 1024 already at the smallest u and v of the last step, keeps
 * those new smallest values in the state and flushes the pairs from the data
 * cache. It repeats that once per primitive the shape has, always on the first
 * one (it never steps on to the next).
 */
void UpdateScrollAnimation(Actor *node, AnimationNodeState *state, f32 dt) {
    ShapeRecord *shape = state->u.scroll.target;

    if (shape != NULL) {
        ShapePrimitive *primitive = &shape->firstPrimitive;
        s32 i;
        f32 scale = 1024.0f;
        s32 primitiveCount = shape->primitiveCount;

        KERO_TWEEN_UV_SCROLL(node, state, dt);
        for (i = 0; i < primitiveCount; i++) {
            s16 shiftU;
            s16 shiftV;
            f32 stepU = scale * (state->u.scroll.speedU * dt);
            f32 stepV = scale * (state->u.scroll.speedV * dt);
            u16 count = primitive->uvCount;
            s16 *pair = (s16 *) ((u8 *) primitive->vertices + primitive->vertexCount * 0x14);
            s32 k;

            /* Shift by the step minus last frame's minimum, kept on a 1024-unit grid. */
            shiftU = state->u.scroll.minU & 0xFFFFFC00;
            shiftV = state->u.scroll.minV & 0xFFFFFC00;
            state->u.scroll.minV = 0x7FFF;
            state->u.scroll.minU = 0x7FFF;
            shiftU = ((s32) stepU) - shiftU;
            shiftV = ((s32) stepV) - shiftV;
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
 *
 * The ANIMATION_KIND_FRAMES case of UpdateAnimationNode: plays a sequence of
 * frames, each held for its own time, and reports the current frame to the
 * node's parent when that is an ACTOR_TYPE_ANIM_BLEND node (frame, next frame and the blend
 * between them are copied into its extraData).
 *
 * Once any pause is over, a finished entry starts the next one: the
 * timer restarts with that entry's duration and its frame is shown; the
 * sequence loops after its last entry, entry 0 counting down `repeatsLeft`.
 * An entry with no duration instead ends the sequence, calling `onFrame`
 * once. While the timer runs, the blend is the eased progress (or `hold`).
 */
void UpdateFrameSequenceAnimation(Actor *node, AnimationNodeState *state, f32 dt) {
    AnimationFrames *seq = &state->u.frames;

    if (seq->count != 0) {
        if (seq->pause > 0.0f) {
            seq->pause -= dt;
        }
        if (!(seq->pause > 0.0f)) {
            if ((state->flags & ANIMATION_FLAG_DONE) && (seq->index != 0 || seq->repeatsLeft != 0)) {
                if (seq->durations[seq->index] > 0.0f) {
                    if (seq->index == 0 && seq->repeatsLeft > 0) {
                        seq->repeatsLeft--;
                    }
                    state->flags &= ~ANIMATION_FLAG_DONE;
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
                if (!(state->flags & ANIMATION_FLAG_DONE)) {
                    seq->blend = StepAnimationProgress(state, dt);
                }
            } else if (!(state->flags & ANIMATION_FLAG_DONE)) {
                seq->blend = seq->hold;
            }

            if ((s32) node->parent->type == ACTOR_TYPE_ANIM_BLEND) {
                AnimBlendState *shown = node->parent->extraData;

                KERO_TWEEN_SHAPE_BLEND(shown);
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
 *
 * The ANIMATION_KIND_GROUP_SCROLL case of UpdateAnimationNode: scrolls the
 * texture coordinates of every shape under the state's target, like
 * UpdateScrollAnimation does for one shape. The shift is worked out once, from
 * the speeds, the frame time and the smallest coordinates of the last step
 * (kept in the state); then each child that is enabled, is not a face mesh and
 * is an ACTOR_TYPE_SHAPE node has every primitive of its shape shifted and flushed from the data
 * cache.
 */
void UpdateGroupScrollAnimation(Actor *node, AnimationNodeState *state, f32 dt) {
    Actor *target = state->target;

    if (target != NULL) {
        f32 scale = 1024.0f;
        f32 stepU = scale * (state->u.scroll.speedU * dt);
        f32 stepV = scale * (state->u.scroll.speedV * dt);
        ShapeTable *shapes = g_scene->shapeTable;
        s16 baseU = (state->u.scroll.minU & 0xFFFFFC00);
        s16 baseV = (state->u.scroll.minV & 0xFFFFFC00);
        s16 shiftU;
        s16 shiftV;
        Actor *child;

        KERO_TWEEN_UV_SCROLL(node, state, dt);
        state->u.scroll.minV = 0x7FFF;
        state->u.scroll.minU = 0x7FFF;
        shiftU = ((s32) stepU - baseU);
        shiftV = ((s32) stepV - baseV);
        KERO_ASSERT(shapes != NULL && target->child != NULL);

        for (child = target->child; child != NULL; child = child->next) {
            if (!(child->flags & (ACTOR_FLAG_DISABLED | ACTOR_FLAG_FACE | ACTOR_FLAG_HIDDEN)) && child->type == ACTOR_TYPE_SHAPE) {
                ShapeRecord *shape = shapes->entries[child->shapeIndex].shape;
                ShapePrimitive *primitive = &shape->firstPrimitive;
                s32 i;

                for (i = 0; i < shape->primitiveCount; i++) {
                    s16 *pair = (s16 *) ((u8 *) primitive->vertices + primitive->vertexCount * 0x14);
                    u16 count = primitive->uvCount;
                    s32 k;

                    for (k = 0; k < count; k++) {
                        s16 u = (pair[0] + shiftU);
                        s16 v = (pair[1] + shiftV);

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
                    primitive = NextShapePrimitive(primitive);
                }
            }
        }
    }
}

/**
 * @note Address: 0x80031980
 * @note Size: 0x1A4
 *
 * Shifts the texture coordinates of every shape under the target of the
 * scroll animation held by `animationNode` (the same children UpdateGroupScrollAnimation
 * scrolls) by a random amount: up to `rangeU` of a texture along u and up to
 * `rangeV` along v, drawn afresh for each primitive. The smallest new
 * coordinates are kept in the state, and the changed pairs flushed.
 */
void ScatterGroupTextureOffsets(Actor *animationNode, f32 rangeU, f32 rangeV) {
    ShapeTable *shapes;
    AnimationNodeState *state = animationNode->extraData;
    Actor *target = state->target;

    if (target != NULL) {
        Actor *child = target->child;

        shapes = g_scene->shapeTable;

        for (; child != NULL; child = child->next) {
            if (!(child->flags & (ACTOR_FLAG_DISABLED | ACTOR_FLAG_FACE | ACTOR_FLAG_HIDDEN)) && child->type == ACTOR_TYPE_SHAPE) {
                ShapeRecord *shape = shapes->entries[child->shapeIndex].shape;
                ShapePrimitive *primitive = &shape->firstPrimitive;
                f32 scale = 1024.0f;
                s32 i;

                for (i = 0; i < shape->primitiveCount; i++) {
                    s16 *pair = (s16 *) ((u8 *) primitive->vertices + primitive->vertexCount * 0x14);
                    u16 count = primitive->uvCount;
                    s16 shiftU = (scale * (rangeU * MTRandomFloat()));
                    f32 shiftVValue = rangeV * MTRandomFloat();
                    s32 k;

                    state->u.scroll.minV = 0x7FFF;
                    state->u.scroll.minU = 0x7FFF;
                    for (k = 0; k < count; k++) {
                        s16 u = (pair[0] + shiftU);
                        s16 v = (pair[1] + (s16) (scale * shiftVValue));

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
                    primitive = NextShapePrimitive(primitive);
                }
            }
        }
    }
}

/* acc += v * k */
static inline void AddScaledVec(Vec *acc, Vec *v, f32 k) {
    ScaleAddVec(acc, v, k, acc);
}

/* uOut = uTan * w and vOut = vTan * w. */
static inline void ScaleTangentPair(Vec *uOut, Vec *vOut, Vec *uTan, Vec *vTan, f32 w) {
    ScaleVec(uOut, uTan, w);
    ScaleVec(vOut, vTan, w);
}

/**
 * @note Address: 0x80030A40
 * @note Size: 0xF40
 *
 * How fast a conveyor belt carries a point: `link` is the scroll surface motion
 * (ANIMATION_KIND_CONVEYOR_BELT) of a node whose model has a scrolling texture,
 * `quadIndex` the quad of the model's face stream under the point. The model is
 * the render slot `node`'s own plus `link->u.conveyorBelt.slotOffset`; its
 * first quad is split into the triangles (0, 1, 3) and (2, 3, 1) and the one
 * `pos` is over (its x and z) picked. At each of that triangle's corners the
 * way position changes with the texture coordinate u and with v is worked out
 * from the corner's edges to its two neighbors on the quad (not the triangle's
 * other corners), and weighted by the barycentric coordinates of `pos` these
 * give the surface's tangent for u and for v at `pos`; `out` is the u one times
 * `link->u.conveyorBelt.scrollU` plus the v one times
 * `link->u.conveyorBelt.scrollV`. In the first triangle, when corners 1 and 2
 * share a texture coordinate, corner 1 takes the edge from 2 to 3 in place of
 * its edge to 2.
 */
s32 GetConveyorBeltVelocity(Actor *node, AnimationNodeState *link, Vec *pos, s32 quadIndex, Vec *out) {
    s32 quadCount;
    Actor *model = g_actorTable[node->actorSlot - 1 + link->u.conveyorBelt.slotOffset];
    ShapeRecord *shape;
    ShapePrimitive *prim;
    u8 *vertices;
    s16 (*uvs)[2];
    u16 *stream;
    s32 triangleCount;
    ScrollQuad *quad;
    Vec *p0;
    Vec *p1;
    Vec *p2;
    s16 *uv3;
    s16 *uv2;
    Vec tmp;
    Vec uTan0;
    Vec vTan0;
    Vec uTan1;
    Vec vTan1;
    Vec uTan2;
    Vec vTan2;
    f32 scrollU;
    f32 bz;
    f32 scrollV;
    f32 x0;
    f32 bx;
    f32 ax;
    f32 z0;
    f32 az;
    f32 z1;
    f32 x3;
    f32 x1;
    f32 z3;
    f32 det;
    f32 inv;
    f32 px;
    f32 w0;
    f32 pz;
    f32 w1;
    f32 w2;
    s16 *uv0;
    s16 *uv1;
    Vec *p3;

    if (model != NULL) {
        shape = GetActorShape(model);
        prim = &shape->firstPrimitive;
        vertices = (u8 *) prim->vertices;
        uvs = (s16(*)[2]) (vertices + prim->vertexCount * 0x14);
        SetGQR6(PSVEC_GQR_S16(10));
        stream = (u16 *) ((u8 *) uvs + prim->uvCount * 4);
        triangleCount = stream[0];
        quadCount = stream[1];
        stream += 2;
        stream += triangleCount * 12;
        if (quadIndex < quadCount) {
            stream += quadIndex * 8;
            quad = (ScrollQuad *) stream;
            uv0 = uvs[quad->uv0];
            p0 = (Vec *) (vertices + quad->vertex0 * 0x14);
            x0 = p0->x;
            p1 = (Vec *) (vertices + quad->vertex1 * 0x14);
            x1 = p1->x;
            uv1 = uvs[quad->uv1];
            p2 = (Vec *) (vertices + quad->vertex2 * 0x14);
            uv2 = uvs[quad->uv2];
            p3 = (Vec *) (vertices + quad->vertex3 * 0x14);
            z0 = p0->z;
            x3 = p3->x;
            uv3 = uvs[quad->uv3];
            z3 = p3->z;
            z1 = p1->z;

            bz = z3 - z0;
            bx = x3 - x0;
            az = z1 - z0;
            ax = x1 - x0;
            det = az * bx - ax * bz;
            if (!(det < 1e-05f)) {
                inv = 1.0f / det;
                pz = pos->z - z0;
                px = pos->x - x0;
                w1 = inv * (pz * bx - px * bz);
                w2 = inv * (az * px - ax * pz);
                w0 = 1.0f - (w1 + w2);
                if (!(w1 < 0.0f || w1 > 1.0f || w2 < 0.0f || w2 > 1.0f || w0 < 0.0f || w0 > 1.0f)) {
                    goto firstTriangle;
                }
            }
            /* else it must be inside (p2, p1, p3), the quad's other half */
            ax = x3 - p2->x;
            az = z3 - p2->z;
            bx = x1 - p2->x;
            bz = z1 - p2->z;
            det = az * bx - ax * bz;
            if (det < 1e-05f) {
                return 0;
            }
            inv = 1.0f / det;
            pz = pos->z - p2->z;
            px = pos->x - p2->x;
            w1 = inv * (pz * bx - px * bz);
            w2 = inv * (az * px - ax * pz);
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
                SetEdgeRate(&uTan1, p2, uv2, p3, uv3, 0);
                AddEdgeRate(&uTan1, &tmp, p1, uv1, p0, uv0, 0);
                SetEdgeRate(&vTan1, p1, uv1, p0, uv0, 1);
                AddEdgeRate(&vTan1, &tmp, p2, uv2, p3, uv3, 1);
            } else {
                CornerTangents(&uTan1, &vTan1, &tmp, p1, uv1, p2, uv2, p0, uv0);
            }
            CornerTangents(&uTan2, &vTan2, &tmp, p3, uv3, p0, uv0, p2, uv2);

combine:
            ScaleTangentPair(out, &tmp, &uTan0, &vTan0, w0);
            AddScaledVec(&tmp, &vTan1, w1);
            ScaleAddVec(out, &uTan1, w1, out);
            AddScaledVec(out, &uTan2, w2);
            AddScaledVec(&tmp, &vTan2, w2);
            scrollU = link->u.conveyorBelt.scrollU;
            ScaleVec(out, out, scrollU);
            scrollV = link->u.conveyorBelt.scrollV;
            AddScaledVec(out, &tmp, scrollV);
            return 1;
        }
    }
    return 0;
}

/**
 * @note Address: 0x80030964
 * @note Size: 0xDC
 *
 * Sets up ANIMATION_KIND_UV_ROTATE of UpdateAnimationNode (a texture-matrix
 * rotation) on `state`: the texture is the one `node`'s shape uses, the item is
 * `entry` of it, the matrix to turn is that item's current one, the angle
 * starts at zero and the rate is `degreesPerSecond` in radians.
 */
void InitUvRotateAnimation(AnimationNodeState *state, Actor *node, s32 entry, f32 degreesPerSecond) {
    DrawItemList *texture = GetTextureCacheSlot(g_renderState.texBindingCache, GetActorShape(node)->firstPrimitive.textureId);

    state->u.uv.texture = texture;
    state->u.uv.entry = entry;
    state->u.uv.m[0] = texture->items[entry].indMtx00;
    state->u.uv.m[1] = texture->items[entry].indMtx10;
    state->u.uv.m[2] = texture->items[entry].indMtx01;
    state->u.uv.m[3] = texture->items[entry].indMtx11;
    state->u.uv.angle = 0.0f;
    state->u.uv.rate = DEG_TO_RAD(degreesPerSecond);
}

/* The node's clock in motion ticks (4800 a second). */
static inline u32 AnimationTick(AnimationNodeState *state) {
    return (s32) (ANIMATION_TICKS_PER_SECOND * state->time);
}

/* UpdateAnimationNode, ANIMATION_KIND_TRACKS: steps a target (or the view)
 * along its position and rotation keyframe tracks. */
static inline void UpdateTracksAnimation(AnimationNodeState *state, f32 dt) {
    Actor *target = state->target;
    u32 tick;

    if (target != NULL) {
        Vec pos;
        Quaternion rot;
        Mtx44 mtx;
        u32 last;

        state->time += dt;
        tick = (s32) (ANIMATION_TICKS_PER_SECOND * state->time);

        if (state->u.tracks.pos.keys != NULL) {
            last = GetVecTrackLastFrame(&state->u.tracks.pos);

            EvaluateVecTrack(&pos, &state->u.tracks.pos, tick > last ? last : tick);
            if (target == ANIMATION_TARGET_VIEW) {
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
            if (target == ANIMATION_TARGET_VIEW) {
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
                target->rot[0].x = mtx[0][0];
                target->rot[0].y = mtx[2][0];
                target->rot[0].z = mtx[1][0];
                target->rot[1].x = mtx[0][1];
                target->rot[1].y = mtx[2][1];
                target->rot[1].z = mtx[1][1];
                target->rot[2].x = -mtx[0][2];
                target->rot[2].y = -mtx[2][2];
                target->rot[2].z = -mtx[1][2];
                target->flags |= ACTOR_FLAG_ROTATED;
            }
        }
    }
}

/* UpdateAnimationNode, ANIMATION_KIND_FOV: eases the view's field of view
 * between two ticks. */
static inline void UpdateFovAnimation(AnimationNodeState *state, f32 dt) {
    void *target = state->target;

    if (target != NULL) {
        u32 tick;

        state->time += dt;
        tick = AnimationTick(state);

        if (target == ANIMATION_TARGET_VIEW && tick >= state->u.fov.startTick) {
            SceneView *view = g_scene->activeView;
            f32 fov;

            if (AnimationTick(state) < state->u.fov.endTick) {
                f32 t = (tick - state->u.fov.startTick) / (f32) (state->u.fov.endTick - state->u.fov.startTick);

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
}

/* UpdateAnimationNode, ANIMATION_KIND_SWAY: bobs the parent model's vertical
 * offset on a sine wave. */
static inline void UpdateSwayAnimation(Actor *node, AnimationNodeState *state, f32 dt) {
    Actor *parent = node->parent;

    if (parent != NULL) {
        ModelExtraData *slot = parent->extraData;

        if (slot != NULL) {
            s32 turns;

            state->u.sway.phase = dt * state->u.sway.rate + state->u.sway.phase;
            turns = (state->u.sway.phase / (2.0f * PI_F));
            if (abs(turns) >= 1) {
                state->u.sway.phase = state->u.sway.phase - (2.0f * PI_F) * turns;
            }
            state->u.sway.offset = state->u.sway.amplitude * SinPoly(state->u.sway.phase);
            if (parent->subtype == MODEL_MODE_PROP) {
                slot->verticalOffset = state->u.sway.offset;
            } else {
                slot->verticalOffset = state->u.sway.offset + state->u.sway.base;
            }
        }
    }
}

/* UpdateAnimationNode, ANIMATION_KIND_SLIDE: moves the parent (or a local
 * target) along the slide from `from` to `to`. */
static inline void UpdateSlideAnimation(Actor *node, AnimationNodeState *state, f32 dt) {
    if (node->parent != NULL && ANIMATION_IS_RUNNING(state)) {
        f32 progress = StepAnimationProgress(state, dt);
        Vec delta;
        Vec next;

        LerpVec3(&next, &state->u.slide.from, &state->u.slide.to, progress);
        SubVec(&delta, &next, &state->u.slide.current);
        state->u.slide.current = next;
        if (state->flags & ANIMATION_FLAG_LOCAL) {
            AddVecInPlace(&((LocalAnimationTarget *) state->target)->position, &delta);
        } else {
            TranslateCollisionTree(node->parent, &delta, FALSE);
        }
    }
}

/* UpdateAnimationNode, ANIMATION_KIND_TURN: turns the parent (or a local
 * target) along the slerp from `from` to `to`. */
static inline void UpdateTurnAnimation(Actor *node, AnimationNodeState *state, f32 dt) {
    if (node->parent != NULL && ANIMATION_IS_RUNNING(state)) {
        f32 progress = StepAnimationProgress(state, dt);
        Mtx44 mtx;
        Quaternion step;
        Quaternion turned;

        QuatSlerp(&step, &state->u.turn.from, &state->u.turn.to, progress);
        NormalizeQuat(&step, &step);
        ConjugateQuatInPlace(&state->u.turn.last);
        QuatMultiply(&turned, &step, &state->u.turn.last);
        state->u.turn.last = step;
        QuatToMtx44(mtx, &turned);
        if (state->flags & ANIMATION_FLAG_LOCAL) {
            Vec *direction = &((LocalAnimationTarget *) state->target)->direction;

            RotatePoint(direction, direction, mtx);
        } else {
            RotateCollisionTree(node->parent, mtx, FALSE);
        }
    }
}

/* UpdateAnimationNode, ANIMATION_KIND_SPIN: spins the parent (or a local
 * target) about an axis. */
static inline void UpdateSpinAnimation(Actor *node, AnimationNodeState *state, f32 dt) {
    f32 progress = StepAnimationProgress(state, dt);
    Mtx44 mtx;
    Quaternion quat;
    AxisAngle axisAngle;

    axisAngle.axis.x = state->u.spin.axis.x;
    axisAngle.axis.y = state->u.spin.axis.y;
    axisAngle.axis.z = state->u.spin.axis.z;
    axisAngle.angle = state->u.spin.angle * progress;
    AxisAngleToQuat(&quat, &axisAngle);
    QuatToMtx44(mtx, &quat);
    if (state->flags & ANIMATION_FLAG_LOCAL) {
        Vec *direction = &((LocalAnimationTarget *) state->target)->direction;

        RotatePoint(direction, direction, mtx);
    } else {
        Actor *parent = node->parent;

        if (parent != NULL) {
            TransformAndNormalizeVectors(mtx, &parent->rot[0], &parent->rot[0], 3);
            parent->flags |= ACTOR_FLAG_ROTATED;
        }
    }
}

/* UpdateAnimationNode, ANIMATION_KIND_SNAP_TO_TRIANGLE: seats the target on a
 * triangle of the parent's vertices. */
static inline void UpdateSnapToTriangleAnimation(Actor *node, AnimationNodeState *state) {
    Actor *target = state->target;
    Actor *parent = node->parent;

    if (target != NULL && parent != NULL) {
        Vec corners[3];

        GetAttachPointPositions(parent, 3, state->u.snap.vertices, corners, 0);
        ComputeTriangleNormal(&target->rot[1], &corners[0], &corners[1], &corners[2]);
        ComputeNormalizedDelta(&target->rot[0], &corners[0], &corners[2]);
        CrossVec(&target->rot[0], &target->rot[1], &target->rot[2]);
        CrossVec(&target->rot[1], &target->rot[2], &target->rot[0]);
        target->flags |= ACTOR_FLAG_ROTATED;
        target->pos.x = (1.0f / 3.0f) * (corners[2].x + (corners[0].x + corners[1].x));
        target->pos.y = (1.0f / 3.0f) * (corners[2].y + (corners[0].y + corners[1].y));
        target->pos.z = (1.0f / 3.0f) * (corners[2].z + (corners[0].z + corners[1].z));
    }
}

/* UpdateAnimationNode, ANIMATION_KIND_PLACE: puts the target at a point in the
 * parent's frame. */
static inline void UpdatePlaceAnimation(Actor *node, AnimationNodeState *state) {
    Actor *target = state->target;
    Actor *parent = node->parent;

    if (target != NULL && parent != NULL) {
        f32 frame[16];

        BuildNodeFrame(frame, parent);
        TransformPoint(&target->pos, &state->u.place.point, frame);
    }
}

/* UpdateAnimationNode, ANIMATION_KIND_PLACE_ROTATED: puts the target at a point
 * in the parent's frame and turns its basis with it. */
static inline void UpdatePlaceRotatedAnimation(Actor *node, AnimationNodeState *state) {
    Actor *target = state->target;
    Actor *parent = node->parent;

    if (target != NULL && parent != NULL) {
        f32 frame[16];

        BuildNodeFrame(frame, parent);
        if (state->flags & ANIMATION_FLAG_LOCAL) {
            LocalAnimationTarget *local = (LocalAnimationTarget *) target;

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
            RotateVectors(frame, &target->rot[0], &state->u.place.direction, 3);
            target->flags |= ACTOR_FLAG_ROTATED;
        }
    }
}

/* UpdateAnimationNode, ANIMATION_KIND_CURVE: steps a target (or the view) along
 * a curve of position and angles. */
static inline void UpdateCurveAnimation(AnimationNodeState *state, f32 dt) {
    Actor *target = state->target;

    if (target != NULL) {
        f32 frame;

        state->time += dt;
        frame = 30.0f * state->time;
        if (state->u.curve.keyCount > 0 && state->u.curve.keys != NULL) {
            Mtx44 mtx;
            f32 values[6];

            if (frame > state->u.curve.lastFrame) {
                frame = state->u.curve.lastFrame;
            }
            EvaluateCurveChannel(&state->u.curve, 6, values, frame);
            RotZXYToMtx44(mtx, DEG_TO_RAD(values[4]), DEG_TO_RAD(values[3]), DEG_TO_RAD(values[5]));
            if (target == ANIMATION_TARGET_VIEW) {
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
                target->rot[0].x = mtx[0][0];
                target->rot[0].y = mtx[0][1];
                target->rot[0].z = mtx[0][2];
                target->rot[1].x = mtx[1][0];
                target->rot[1].y = mtx[1][1];
                target->rot[1].z = mtx[1][2];
                target->rot[2].x = mtx[2][0];
                target->rot[2].y = mtx[2][1];
                target->rot[2].z = mtx[2][2];
                target->flags |= ACTOR_FLAG_ROTATED;
            }
        }
    }
}

/* UpdateAnimationNode, ANIMATION_KIND_SEQUENCE: starts the next timer run of a
 * sequence once the current one is done. */
static inline void UpdateSequenceAnimation(Actor *node, AnimationNodeState *state, f32 dt) {
    AnimationSequence *seq = &state->u.sequence;

    if (seq->count != 0 && (state->flags & ANIMATION_FLAG_DONE) && (seq->index != 0 || seq->repeatsLeft != 0)
        && seq->durations[seq->index] > 0.0f) {
        if (seq->index == 0 && seq->repeatsLeft > 0) {
            seq->repeatsLeft--;
        }
        state->flags &= ~ANIMATION_FLAG_DONE;
        state->time = 0.0f;
        state->duration = seq->durations[seq->index];
        seq->index = (seq->index + 1) % seq->count;
    }
}

/* UpdateAnimationNode, ANIMATION_KIND_UV_ROTATE: turns a texture matrix. */
static inline void UpdateUvRotateAnimation(Actor *node, AnimationNodeState *state, f32 dt) {
    if (state->u.uv.texture != NULL) {
        DrawItemRecord *entry;
        f32 sinA;
        f32 cosA;

        KERO_TWEEN_TEXTURE_SPIN(node, state);
        SinCosPoly(&sinA, &cosA, state->u.uv.angle);
        entry = &state->u.uv.texture->items[state->u.uv.entry];
        entry->indMtx00 = state->u.uv.m[0] * cosA + state->u.uv.m[1] * sinA;
        entry->indMtx10 = -state->u.uv.m[0] * sinA + state->u.uv.m[1] * cosA;
        entry->indMtx01 = state->u.uv.m[2] * cosA + state->u.uv.m[3] * sinA;
        entry->indMtx11 = -state->u.uv.m[2] * sinA + state->u.uv.m[3] * cosA;
        state->u.uv.angle = state->u.uv.rate * dt + state->u.uv.angle;
        if (state->u.uv.angle > (2.0f * PI_F)) {
            state->u.uv.angle -= (2.0f * PI_F);
        } else if (state->u.uv.angle < -(2.0f * PI_F)) {
            state->u.uv.angle += (2.0f * PI_F);
        }
    }
}

/**
 * @note Address: 0x8002F8D8
 * @note Size: 0x108C
 *
 * The per-frame callback of animation nodes (ACTOR_TYPE_ANIMATION, entry 7
 * of the table TickCollisionTreeSiblings dispatches through): the state's
 * kind picks the motion that steps by the frame time (dt) and moves the
 * state's target, or the parent node for kinds that drive it.
 *
 * TRACKS plays position and rotation tracks (the position's y and z swap
 * places, and the rotation matrix's rows become the target's basis; a
 * target of ANIMATION_TARGET_VIEW is the scene's active camera instead);
 * FOV blends the camera's field of view between two ticks; SWAY sways a
 * parent render slot's vertical offset on a sine; SLIDE and TURN move by
 * the eased progress' step, on the parent tree or on a local target; SPIN
 * spins about an axis; SNAP_TO_TRIANGLE places the parent's basis on a
 * triangle of its own vertices; PLACE and PLACE_ROTATED put the target at a
 * point in the parent's frame; CURVE plays a curve of position and angles;
 * SEQUENCE starts the next entry of a sequence; UV_ROTATE turns a texture
 * matrix. TRANSITION, SCROLL, KEYFRAME_TIMER, TEXTURE_KEYFRAMES, FRAMES,
 * YAW_SPIN, MATRIX_SPIN, GROUP_SCROLL, CALLBACK, FADE and FOLLOW are stepped
 * by their own updaters, and any other kind does nothing.
 */
s32 UpdateAnimationNode(Scene *scene, Actor *node) {
    AnimationNodeState *state = node->extraData;

    switch (state->kind) {
    case ANIMATION_KIND_TRANSITION:
        UpdateTransitionAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_TRACKS:
        UpdateTracksAnimation(state, scene->frameDt);
        break;
    case ANIMATION_KIND_FOV:
        UpdateFovAnimation(state, scene->frameDt);
        break;
    case ANIMATION_KIND_SWAY:
        UpdateSwayAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_SLIDE:
        UpdateSlideAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_TURN:
        UpdateTurnAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_SPIN:
        UpdateSpinAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_SNAP_TO_TRIANGLE:
        UpdateSnapToTriangleAnimation(node, state);
        break;
    case ANIMATION_KIND_PLACE:
        UpdatePlaceAnimation(node, state);
        break;
    case ANIMATION_KIND_PLACE_ROTATED:
        UpdatePlaceRotatedAnimation(node, state);
        break;
    case ANIMATION_KIND_CURVE:
        UpdateCurveAnimation(state, scene->frameDt);
        break;
    case ANIMATION_KIND_SCROLL:
        UpdateScrollAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_FRAMES:
        UpdateFrameSequenceAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_SEQUENCE:
        UpdateSequenceAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_KEYFRAME_TIMER:
        StepColorKeyframeAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_TEXTURE_KEYFRAMES:
        StepTextureKeyframeAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_YAW_SPIN:
        UpdateYawSpinAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_MATRIX_SPIN:
        UpdateMatrixSpinAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_GROUP_SCROLL:
        UpdateGroupScrollAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_CALLBACK:
        UpdateCallbackAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_FADE:
        UpdateFadeAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_FOLLOW:
        UpdateFollowAnimation(node, state, scene->frameDt);
        break;
    case ANIMATION_KIND_UV_ROTATE:
        UpdateUvRotateAnimation(node, state, scene->frameDt);
        break;
    }
    return 0;
}
