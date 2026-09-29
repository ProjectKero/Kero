#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AlignedMtx44.h"
#include "game/BuildFacingBasisMtx44.h"
#include "game/PsVec.h"
#include "game/RotatePoint.h"
#include "game/SceneCamera.h"
#include "game/UnitAxes.h"
#include "game/UpdateSceneViewSideOrbit.h"

/**
 * @note Address: 0x800BDFC0
 * @note Size: 0xC8
 * @note Match: 72% (fuzzy)
 *
 * Camera mode 8 (entry 8 of the status table): looks at the followed actor's
 * position plus the view's target offset from `sideDistance` along
 * `sideAxis` turned by the actor's level heading basis, Y axis up. Unlike
 * its neighbours it does not check that there is a followed actor.
 *
 * NonMatching: retail's AddVec/ScaleAddVec pair keeps the look point in
 * registers between the two (it stores it to the stack only afterwards);
 * AddVec + ScaleAddVec here store it and load it back.
 */
void UpdateSceneViewSideOrbit(SceneView *view, f32 dt) {
    Actor *target = view->followTarget;
    AlignedMtx44 basis;
    Vec side;
    Vec look;

    BuildFacingBasisMtx44(basis.m, target);
    RotatePoint(&side, &view->sideAxis, basis.m);
    AddVec(&look, &target->pos, &view->targetOffset);
    ScaleAddVec(&view->camera.eye, &side, view->sideDistance, &look);
    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &look, &g_unitAxes[1]);
}
