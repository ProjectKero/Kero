#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/PsVec.h"
#include "game/SceneCamera.h"
#include "game/SceneViewConstants.h"
#include "game/UnitAxes.h"
#include "game/UpdateSceneViewChaseTarget.h"
#include "game/Vec3NormalizeH.h"

/**
 * @note Address: 0x800BE398
 * @note Size: 0xE0
 * @note Match: 100% (fuzzy)
 *
 * Camera mode 4 (entry 4 of the status table): the same easing as mode 5
 * (UpdateFollowSceneViewCamera) without its angle limit. The goal is the
 * followed actor's position plus the view's target offset; the look target
 * moves toward it at five times the remaining distance per second, and the
 * camera, staying where it is, is re-aimed at it with the Y axis up.
 */
void UpdateSceneViewChaseTarget(SceneView *view, f32 dt) {
    Vec dir;
    Vec goal;
    f32 speed;
    f32 step;

    if (view->followTarget != NULL) {
        AddVec(&goal, &view->followTarget->pos, &view->targetOffset);
        SubVec(&dir, &goal, &view->lookTarget);
        speed = kSceneViewCatchUpRate * NormalizeVec3(&dir);
        step = speed * dt;
        ScaleAddVec(&view->lookTarget, &dir, step, &view->lookTarget);
        SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
    }
}
