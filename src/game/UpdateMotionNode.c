#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <stdlib.h>
#include "game/AlignedMtx44.h"
#include "game/CollisionTree.h"
#include "game/CosPoly.h"
#include "game/CurveKey.h"
#include "game/FloatEpsilon.h"
#include "game/LerpVec3.h"
#include "game/MotionNodeState.h"
#include "game/PsVec.h"
#include "game/QuatMath.h"
#include "game/QuatSlerp.h"
#include "game/QuatToMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/RenderSlotExtraData.h"
#include "game/RotateVectors.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SinCosPoly.h"
#include "game/SinPoly.h"
#include "game/TransformAndNormalizeVectors.h"
#include "game/TransformPoint.h"
#include "game/UpdateSceneViewProjection.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/ComputeTriangleNormal.h"
#include "game/fabsf.h"
#include "game/fn_8012B7E4.h"
#include "game/sweep_data/UpdateMotionNode.h"

/* Motion time is counted in 4800ths of a second. */
#define MOTION_TICKS_PER_SECOND 4800.0f

/* Steps the shared timer by dt: a motion that is not looping stops at its
 * duration and is flagged done, one that is looping runs on and wraps at
 * twice the duration. Returns how far along it is, eased by its curve. */
static inline f32 StepMotionProgress(MotionNodeState *state, f32 dt) {
    f32 progress;

    state->time += dt;
    if (state->time > state->duration) {
        if (!(state->flags & MOTION_FLAG_LOOP)) {
            state->time = state->duration;
            state->flags |= MOTION_FLAG_DONE;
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
    case 0:
        if (progress > 1.0f) {
            progress = 2.0f - progress;
        }
        break;
    case 1:
        if (progress > 1.0f) {
            progress = 2.0f - progress;
        }
        progress = (3.0f - 2.0f * progress) * (progress * progress);
        break;
    case 2:
        progress = SinPoly(3.14159274f * progress * 0.5f);
        break;
    case 3:
        progress = 1.0f - CosPoly(3.14159274f * progress * 0.5f);
        break;
    }
    return progress;
}

/* Whether a timed motion still has anything to do. */
#define MOTION_IS_RUNNING(state) ((state)->time < (state)->duration || ((state)->flags & MOTION_FLAG_LOOP))

/* The rows of a matrix that maps to a node's frame, the way TransformPoint
 * reads them: its basis rows, then its position. */
static inline void BuildNodeFrame(f32 m[16], CollisionNode *node) {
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

/**
 * @note Address: 0x8002F8D8
 * @note Size: 0x108C
 *
 * The per-frame callback of scripted-motion nodes (treeState 8, entry 7 of
 * the table fn_80022718 dispatches through): the state's kind picks the
 * motion that steps by the frame time (dt) and moves the
 * state's target, or the parent node for kinds that drive it.
 *
 * Kind 0 plays position and rotation tracks (the rotation matrix's rows
 * become the target's basis; a target of MOTION_TARGET_VIEW is the scene's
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
 * NonMatching: register numbering (the node, target and tick swap
 * callee-saved registers), kind 0's argument setup order around the clamp,
 * and the frame matrices of kinds 9 and 11, which share one helper where
 * retail has two copies. Its jump table is this unit's own .data.
 */
void UpdateMotionNode(Scene *scene, CollisionNode *node) {
    MotionNodeState *state = (MotionNodeState *) node->extraData;

    switch (state->kind) {
    case 1:
        fn_800321B0(node, state, scene->frameDt);
        break;
    case 0: {
        f32 dt = scene->frameDt;
        CollisionNode *target = (CollisionNode *) state->target;

        if (target != NULL) {
            u32 tick;
            Mtx44 mtx;
            Quaternion rot;
            Vec pos;

            state->time += dt;
            tick = (s32) (MOTION_TICKS_PER_SECOND * state->time);

            if (state->u.tracks.pos.keys != NULL) {
                u32 last = GetVecTrackLastFrame(&state->u.tracks.pos);
                u32 frame = tick;

                if (frame > last) {
                    frame = last;
                }
                EvaluateVecTrack(&pos, &state->u.tracks.pos, frame);
                if (target == MOTION_TARGET_VIEW) {
                    Vec *eye = &g_scene->activeView->camera.eye;

                    eye->x = pos.x;
                    eye->y = pos.y;
                    eye->z = pos.z;
                } else {
                    target->pos.x = pos.x;
                    target->pos.y = pos.y;
                    target->pos.z = pos.z;
                }
            }

            if (state->u.tracks.rot.keys != NULL) {
                u32 last = GetQuatTrackLastFrame(&state->u.tracks);

                if (tick > last) {
                    tick = last;
                }
                EvaluateQuatTrack(&rot, &state->u.tracks, tick);
                QuatToMtx44(mtx, (f32 *) &rot);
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
                    target->flags |= COLLISION_NODE_FLAG_ROTATED;
                }
            }
        }
        break;
    }
    case 3: {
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
    case 4: {
        f32 dt = scene->frameDt;
        CollisionNode *parent = node->parent;

        if (parent != NULL) {
            RenderSlotExtraData *slot = (RenderSlotExtraData *) parent->extraData;

            if (slot != NULL) {
                s32 turns;

                state->u.sway.phase = dt * state->u.sway.rate + state->u.sway.phase;
                turns = (s32) (state->u.sway.phase / 6.28318548f);
                if (abs(turns) >= 1) {
                    state->u.sway.phase = state->u.sway.phase - 6.28318548f * (f32) turns;
                }
                state->u.sway.offset = state->u.sway.amplitude * SinPoly(state->u.sway.phase);
                if (parent->unk17 == 6) {
                    slot->verticalOffset = state->u.sway.offset;
                } else {
                    slot->verticalOffset = state->u.sway.offset + state->u.sway.base;
                }
            }
        }
        break;
    }
    case 5: {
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
    case 6: {
        f32 dt = scene->frameDt;

        if (node->parent != NULL && MOTION_IS_RUNNING(state)) {
            f32 progress = StepMotionProgress(state, dt);
            Quaternion step;
            Quaternion turned;
            Mtx44 mtx;
            Quaternion *last = &state->u.turn.last;

            QuatSlerp((f32 *) &step, (f32 *) &state->u.turn.from, (f32 *) &state->u.turn.to, progress);
            NormalizeQuat(&step, &step);
            last->x = -last->x;
            last->y = -last->y;
            last->z = -last->z;
            QuatMultiply(&turned, &step, last);
            *last = step;
            QuatToMtx44(mtx, (f32 *) &turned);
            if (state->flags & MOTION_FLAG_LOCAL) {
                Vec *direction = &((LocalMotionTarget *) state->target)->direction;

                RotatePoint(direction, direction, mtx);
            } else {
                RotateCollisionTree(node->parent, mtx, FALSE);
            }
        }
        break;
    }
    case 22: {
        f32 dt = scene->frameDt;
        f32 progress = StepMotionProgress(state, dt);
        f32 axisAngle[4];
        Quaternion quat;
        Mtx44 mtx;

        axisAngle[0] = state->u.spin.axis.x;
        axisAngle[1] = state->u.spin.axis.y;
        axisAngle[2] = state->u.spin.axis.z;
        axisAngle[3] = state->u.spin.angle * progress;
        AxisAngleToQuat(&quat, axisAngle);
        QuatToMtx44(mtx, (f32 *) &quat);
        if (state->flags & MOTION_FLAG_LOCAL) {
            Vec *direction = &((LocalMotionTarget *) state->target)->direction;

            RotatePoint(direction, direction, mtx);
        } else {
            CollisionNode *parent = node->parent;

            if (parent != NULL) {
                TransformAndNormalizeVectors(mtx, &parent->basisRow0, &parent->basisRow0, 3);
                parent->flags |= COLLISION_NODE_FLAG_ROTATED;
            }
        }
        break;
    }
    case 8: {
        CollisionNode *target = (CollisionNode *) state->target;

        if (target != NULL && node->parent != NULL) {
            Vec corners[3];

            fn_8012B7E4(node->parent, 3, state->u.snap.vertices, corners, 0);
            ComputeTriangleNormal(&target->basisRow1, &corners[0], &corners[1], &corners[2]);
            ComputeNormalizedDelta(&target->basisRow0, &corners[0], &corners[2]);
            CrossVec(&target->basisRow0, &target->basisRow1, &target->basisRow2);
            CrossVec(&target->basisRow1, &target->basisRow2, &target->basisRow0);
            target->flags |= COLLISION_NODE_FLAG_ROTATED;
            target->pos.x = 0.333333343f * (corners[2].x + (corners[0].x + corners[1].x));
            target->pos.y = 0.333333343f * (corners[2].y + (corners[0].y + corners[1].y));
            target->pos.z = 0.333333343f * (corners[2].z + (corners[0].z + corners[1].z));
        }
        break;
    }
    case 9: {
        CollisionNode *target = (CollisionNode *) state->target;

        if (target != NULL && node->parent != NULL) {
            f32 frame[16];

            BuildNodeFrame(frame, node->parent);
            TransformPoint(&target->pos, &state->u.place.point, frame);
        }
        break;
    }
    case 11: {
        CollisionNode *target = (CollisionNode *) state->target;

        if (target != NULL && node->parent != NULL) {
            f32 frame[16];

            BuildNodeFrame(frame, node->parent);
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
                target->flags |= COLLISION_NODE_FLAG_ROTATED;
            }
        }
        break;
    }
    case 14: {
        f32 dt = scene->frameDt;
        CollisionNode *target = (CollisionNode *) state->target;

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
                RotZXYToMtx44(mtx, 3.14159274f * values[4] / 180.0f, 3.14159274f * values[3] / 180.0f, 3.14159274f * values[5] / 180.0f);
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
                    target->flags |= COLLISION_NODE_FLAG_ROTATED;
                }
            }
        }
        break;
    }
    case 15:
        fn_80031FD0(node, state, scene->frameDt);
        break;
    case 18:
        fn_80031CB4(node, state, scene->frameDt);
        break;
    case 19:
        if (state->u.sequence.count != 0 && (state->flags & MOTION_FLAG_DONE)
            && (state->u.sequence.index != 0 || state->u.sequence.repeatsLeft != 0)
            && state->u.sequence.durations[state->u.sequence.index] > 0.0f) {
            if (state->u.sequence.index == 0 && state->u.sequence.repeatsLeft > 0) {
                state->u.sequence.repeatsLeft--;
            }
            state->flags &= ~MOTION_FLAG_DONE;
            state->time = 0.0f;
            state->duration = state->u.sequence.durations[state->u.sequence.index];
            state->u.sequence.index = (state->u.sequence.index + 1) % state->u.sequence.count;
        }
        break;
    case 16:
        fn_80032DE4(node, state, scene->frameDt);
        break;
    case 17:
        fn_80032CA0(node, state, scene->frameDt);
        break;
    case 20:
        fn_80032AC0(node, state, scene->frameDt);
        break;
    case 21:
        fn_80055010(node, state, scene->frameDt);
        break;
    case 23:
        fn_80031B24(node, state, scene->frameDt);
        break;
    case 26:
        InvokeOptionalFieldCallback(node, state);
        break;
    case 27:
        fn_80032840(node, state, scene->frameDt);
        break;
    case 29:
        fn_800876C4(node, state, scene->frameDt);
        break;
    case 30: {
        f32 dt = scene->frameDt;
        if (state->u.uv.texture != NULL) {
            f32 sinA;
            f32 cosA;
            UvAnimEntry *entry;

            SinCosPoly(&sinA, &cosA, state->u.uv.angle);
            entry = &state->u.uv.texture->entries[state->u.uv.entry];
            entry->m[0] = state->u.uv.m[0] * cosA + state->u.uv.m[1] * sinA;
            entry->m[1] = -state->u.uv.m[0] * sinA + state->u.uv.m[1] * cosA;
            entry->m[2] = state->u.uv.m[2] * cosA + state->u.uv.m[3] * sinA;
            entry->m[3] = -state->u.uv.m[2] * sinA + state->u.uv.m[3] * cosA;
            state->u.uv.angle = state->u.uv.rate * dt + state->u.uv.angle;
            if (state->u.uv.angle > 6.28318548f) {
                state->u.uv.angle = state->u.uv.angle - 6.28318548f;
            } else if (state->u.uv.angle < -6.28318548f) {
                state->u.uv.angle = state->u.uv.angle + 6.28318548f;
            }
        }
        break;
    }
    }
}
