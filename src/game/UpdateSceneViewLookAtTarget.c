#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/UpdateSceneViewLookAtTarget.h"
#include "game/SceneCamera.h"
#include "game/UnitAxes.h"
#include "game/PsVec.h"
#include "game/Actor.h"

/**
 * @note Address: 0x800BDF60
 * @note Size: 0x60
 * @note Match: 100.00% (fuzzy)
 *
 * For a view following an actor: puts the look target at the actor's
 * position plus the view's target offset and re-aims the camera at it.
 */
void UpdateSceneViewLookAtTarget(SceneView *view) {
    if (view->followTarget != NULL) {
        AddVec(&view->lookTarget, &view->followTarget->pos, &view->targetOffset);
        SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
    }
}
