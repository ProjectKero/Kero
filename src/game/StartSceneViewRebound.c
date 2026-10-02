#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/MTRandom.h"
#include "game/OctreeCollision.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"
#include "game/SceneViewConstants.h"
#include "game/SharedConstants.h"
#include "game/StartSceneViewRebound.h"
#include "game/UnitAxes.h"
#include "game/GetSweepPathApexPoint.h"
#include "game/RewindActorSnapshot.h"

/**
 * @note Address: 0x800BCD38
 * @note Size: 0x238
 *
 * Starts scene view status 9 on `target`: the view follows it with no
 * offset, then the eye is put 1.5 units from it along a direction turned 30
 * degrees to a random side. That direction is the target's own motion
 * heading mirrored about the up axis when the sweep path gives one of at
 * least half a unit, else its stored direction reversed. The eye is lifted
 * above the ground there, the target saves a position snapshot and the
 * camera looks at it from there.
 */
void StartSceneViewRebound(SceneView *view, Actor *target) {
    AlignedMtx44 turn;
    Vec away;
    Vec heading;
    f32 dist; /* first the heading's height along up, then the ground height under the eye */

    view->followTarget = target;
    view->targetOffset.x = kZeroInitDefault;
    view->targetOffset.y = kZeroInitDefault;
    view->targetOffset.z = kZeroInitDefault;
    AddVec(&view->lookTarget, &target->pos, &view->targetOffset);
    view->lookTargetStart.x = view->lookTarget.x;
    view->lookTargetStart.y = view->lookTarget.y;
    view->lookTargetStart.z = view->lookTarget.z;
    view->status = 9;

    if (GetSweepPathApexPoint(target, &heading) == 0
        || ComputeNormalizedDelta(&heading, &target->pos, &heading) < kZeroPointFiveInitDefault) {
        ScaleVec(&away, (Vec *) ((u8 *) target->extraData + 0xF8), lbl_8029EE1C);
    } else {
        dist = DotVec(&g_unitAxes[1], &heading);
        ScaleVec(&away, &g_unitAxes[1], kSceneViewMinFollowDistance * dist);
        SubVec(&away, &away, &heading);
    }

    RotYToMtx44(turn.m, (MTRandomSmall() & 1) ? lbl_8029EE24 : kNegativeThirtyDegreesInRadians);
    RotatePoint(&away, &away, turn.m);
    ScaleAddVec(&view->camera.eye, &away, kOnePointFive, &target->pos);
    if (FindNearestNodeAndStoreResult(g_scene->field0x1C, view, &dist) != 0) {
        if (view->camera.eye.y < lbl_8029EE28 + dist) {
            view->camera.eye.y = lbl_8029EE28 + dist;
        }
    }
    RewindActorSnapshot(target, 0x14);
    AddVec(&view->lookTarget, &target->pos, &view->targetOffset);
    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
}
