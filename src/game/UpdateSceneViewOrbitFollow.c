#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/fabsf.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/OctreeCollision.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"
#include "game/SceneViewConstants.h"
#include "game/UnitAxes.h"
#include "game/UpdateSceneViewOrbitFollow.h"
#include "game/Vec3NormalizeH.h"

extern const f32 kZeroInitDefault;
extern const f32 kZeroPointFiveInitDefault;

/**
 * @note Address: 0x800BE6BC
 * @note Size: 0x4CC
 * @note Match: 99.7% (fuzzy)
 *
 * Camera modes 1 and 17 (entries 1 and 17 of the status table): an orbit
 * camera behind the followed actor. Each step it
 *  - eases the pitch in unk338 toward the goal pitch in unk334 (a sixteenth
 *    of the way per step), and the follow distance in unk340 toward unk33C
 *    (or, while bit 0 of unk2F1 says the last step was pushed by geometry,
 *    lets it shrink by 0.1 down to 2);
 *  - builds the eye's step from the spring on its distance to the actor
 *    (as in UpdateSceneViewSpringFollow) plus a pull toward the point on the
 *    orbit at the current heading, tilted by the pitch;
 *  - while bit 1 of unk2F1 is set, also closes a quarter of the way to
 *    eyeGoal (clearing the bit once it is within 0.1);
 *  - pushes the step out of the octree, moves the eye, eases the look
 *    target toward the actor and re-aims the camera, Y axis up.
 *
 * NonMatching: register numbering only. Retail keeps the step scale in f31
 * and the inlined cross product's temporaries in f29/f30 (here it is the
 * other way round), and loads two operands of the pull's ScaleAddVec in the
 * opposite order.
 */
void UpdateSceneViewOrbitFollow(SceneView *view, f32 dt) {
    AlignedMtx44 rot;
    Vec w;
    Vec target;
    Vec step;
    Vec flat;
    Vec axis;
    Actor *actor = view->followTarget;
    f32 stepScale;
    f32 pullScale;
    f32 goalScale;
    f32 catchUp;
    f32 dist;
    f32 pitch;
    f32 eased;
    f32 spring;
    f32 speed;
    f32 pull;

    if (actor != NULL) {
        pitch = view->unk334;
        eased = view->unk338;
        dist = pitch - eased;
        if (fabsf(dist) > kSceneViewEpsilon) {
            pitch = dist * kSceneViewPitchEase + eased;
            view->unk338 = pitch;
        }
        AddVec(&target, &actor->pos, &view->targetOffset);
        if (view->unk2F1 & 1) {
            if (view->unk340 > kSceneViewMinFollowDistance) {
                view->unk340 = view->unk340 - kSceneViewPushbackShrink;
            }
        } else {
            eased = view->unk33C;
            dist = eased - view->unk340;
            if (fabsf(dist) > kSceneViewEpsilon) {
                view->unk340 = dt * (view->unk348 * dist) + view->unk340;
            }
            view->unk344 = view->unk340;
        }
        SubVec(&w, &view->camera.eye, &target);
        SubVec(&step, &view->lookTargetStart, &target);
        ScaleVec(&step, &step, dt);
        dist = NormalizeVec3(&w);
        spring = view->unk348 * (view->unk340 - dist) + view->unk34C * DotVec(&w, &step) / dist;
        stepScale = spring * dt;
        ScaleVec(&step, &w, stepScale);
        SubVec(&w, &view->camera.eye, &target);
        dist = ComputeDistance3D(&w.x);
        flat.x = w.x;
        flat.y = kZeroInitDefault;
        flat.z = w.z;
        if (NormalizeVec3(&flat) > kSceneViewEpsilon) {
            CrossVec(&g_unitAxes[1], &flat, &axis);
            ScaleVec(&flat, &flat, dist);
            AxisAngleToMtx44(rot.m, &axis, pitch);
            RotatePoint(&flat, &flat, rot.m);
            SubVec(&flat, &flat, &w);
            pull = view->unk348 * NormalizeVec3(&flat);
            pullScale = pull * dt;
            ScaleAddVec(&step, &flat, pullScale, &step);
        }
        if (view->unk2F1 & 2) {
            SubVec(&w, &view->eyeGoal, &view->camera.eye);
            if (DotVec(&w, &w) < kSceneViewGoalSnapDistSq) {
                view->unk2F1 &= ~2;
            }
            goalScale = kSceneViewGoalCatchUp;
            ScaleAddVec(&step, &w, goalScale, &step);
        }
        if (g_scene->field0x1C != NULL) {
            if (PushSphereOutOfOctree(g_scene->field0x1C, &view->camera.eye, &step, &w, kZeroPointFiveInitDefault)) {
                view->unk2F1 |= 1;
                AddVecInPlace(&step, &w);
            } else {
                view->unk2F1 &= ~1;
            }
        }
        AddVecInPlace(&view->camera.eye, &step);
        SubVec(&w, &target, &view->lookTarget);
        speed = kSceneViewCatchUpRate * NormalizeVec3(&w);
        catchUp = speed * dt;
        ScaleAddVec(&view->lookTarget, &w, catchUp, &view->lookTarget);
        SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
        view->lookTargetStart = target;
    }
}
