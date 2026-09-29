#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/AlignedMtx44.h"
#include "game/CollisionTree.h"
#include "game/LerpVec3.h"
#include "game/MotionNodeState.h"
#include "game/MotionProgress.h"
#include "game/PsVec.h"
#include "game/QuatMath.h"
#include "game/QuatSlerp.h"
#include "game/QuatToMtx44.h"
#include "game/RotatePoint.h"
#include "game/RotateVectors.h"
#include "game/Scene.h"
#include "game/UpdateSceneViewProjection.h"

/**
 * @note Address: 0x800321B0
 * @note Size: 0x39C
 *
 * Kind 1 of UpdateMotionNode: a transition that moves the target (a node,
 * the scene's active camera, or a local target) by any combination of a
 * slide (like kind 5), a turn (like kind 6) and a change of field of view,
 * all by the same eased progress of the shared timer. Which of them run is
 * set by the low three flag bits.
 *
 * NonMatching: retail conjugates the last turn's quaternion with paired-single
 * ops; this writes it per component. The unit's constants also come from the
 * shared .sdata2 pool of the whole motion system.
 */
void UpdateTransitionMotion(CollisionNode *node, MotionNodeState *state, f32 dt) {
    CollisionNode *target = (CollisionNode *) state->target;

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

            QuatSlerp((f32 *) &step, (f32 *) &state->u.turn.from, (f32 *) &state->u.turn.to, progress);
            NormalizeQuat(&step, &step);
            state->u.turn.last.x = -state->u.turn.last.x;
            state->u.turn.last.y = -state->u.turn.last.y;
            state->u.turn.last.z = -state->u.turn.last.z;
            QuatMultiply(&turned, &step, &state->u.turn.last);
            state->u.turn.last = step;
            QuatToMtx44(mtx.m, (f32 *) &turned);
            if (target == MOTION_TARGET_VIEW) {
                Vec *right = &g_scene->activeView->camera.right;

                RotateVectors(mtx.m, right, right, 3);
            } else if (state->flags & MOTION_FLAG_LOCAL) {
                Vec *direction = &((LocalMotionTarget *) target)->direction;

                RotatePoint(direction, direction, mtx.m);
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
