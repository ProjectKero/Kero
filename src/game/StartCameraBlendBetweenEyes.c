#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"
#include "game/SetVec3.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/UnitAxes.h"
#include "game/StartCameraBlendBetweenEyes.h"

extern const f32 lbl_8029E524; /* the angle the direction between the actors is turned by */

/**
 * @note Address: 0x80083B50
 * @note Size: 0x16C
 * @note Match: 100% (fuzzy)
 *
 * Starts camera mode 15 (a timed blend between two eyes) on `view`, which
 * follows `target`: takes the direction from `from` to `target`, turns it
 * by a fixed angle about Y and puts the two eyes on it, `nearDistance` and
 * `farDistance` from `from`. Runs the blend for `duration` seconds,
 * puts the eye at the first one, points the look target at `target` and aims
 * the camera, Y axis up.
 */
void StartCameraBlendBetweenEyes(SceneView *view, Actor *from, Actor *target, f32 nearDistance, f32 farDistance, f32 duration) {
    Vec dir;
    AlignedMtx44 rot;

    ComputeNormalizedDelta(&dir, &from->pos, &target->pos);
    RotYToMtx44(rot.m, lbl_8029E524);
    RotatePoint(&dir, &dir, rot.m);
    ScaleAddVec(&view->blendFrom, &dir, nearDistance, &from->pos);
    ScaleAddVec(&view->blendTo, &dir, farDistance, &from->pos);
    view->followTarget = target;
    view->partner = from;
    view->blendTime = lbl_8029E50C;
    view->blendDuration = duration;
    SetVec3(&view->camera.eye.x, view->blendFrom.x, view->blendFrom.y, view->blendFrom.z);
    SetupVec3AddPairedSingle(view, target, lbl_8029E50C, lbl_8029E50C, lbl_8029E50C);
    view->lookTargetStart = view->lookTarget;
    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
}
