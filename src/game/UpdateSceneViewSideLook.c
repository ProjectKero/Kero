#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/PsVec.h"
#include "game/SceneCamera.h"
#include "game/UpdateSceneViewSideLook.h"
#include "game/Vec3NormalizeH.h"

/**
 * @note Address: 0x800BDE9C
 * @note Size: 0xC4
 * @note Match: 100% (fuzzy)
 *
 * Camera mode 10 (entry 10 of the status table): with a followed actor, the
 * look target is its position plus the view's target offset; the camera
 * looks at it from where it is, with the line of sight crossed with
 * `sideAxis` (and normalised) as its up vector.
 */
void UpdateSceneViewSideLook(SceneView *view, f32 dt) {
    Vec dir;

    if (view->followTarget != NULL) {
        AddVec(&view->lookTarget, &view->followTarget->pos, &view->targetOffset);
        SubVec(&dir, &view->lookTarget, &view->camera.eye);
        CrossVec(&dir, &view->sideAxis, &dir);
        NormalizeVec3(&dir);
        SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &dir);
    }
}
