#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildRotationMatrices.h"
#include "game/OrbitSceneViewCamera.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"
#include "game/UnitAxes.h"
#include "game/NormalizeVec3Into.h"

extern const f32 lbl_8029EE60; /* 0.3f: zoomed-in share of the follow distance */

/**
 * @note Address: 0x800BDAA8
 * @note Size: 0x1A8
 *
 * Places the view's camera behind its followed actor, looking along
 * `direction` tilted by the view's pitch (unk334), at the follow distance
 * (unk344, or 0.3 of unk33C when `zoomed`), and resets the look target to
 * the actor.
 */
void OrbitSceneViewCamera(SceneView *view, Vec *direction, BOOL zoomed) {
    Vec dir;
    Vec target;
    AlignedMtx44 rot;

    NormalizeVec3Into(&dir, &direction->x);
    CrossVec(&g_unitAxes[1], &dir, &target);
    AxisAngleToMtx44(rot.m, &target.x, -view->unk334);
    RotatePoint(&dir, &dir, rot.m);
    AddVec(&target, &view->followTarget->pos, &view->targetOffset);
    if (zoomed) {
        view->unk340 = lbl_8029EE60 * view->unk33C;
    } else {
        view->unk340 = view->unk344;
    }
    ScaleAddVec(&view->camera.eye, &dir, -view->unk340, &target);
    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &target, &g_unitAxes[1]);
    view->lookTargetStart = target;
    view->lookTarget = view->lookTargetStart;
    view->unk2F1 = 0;
}
