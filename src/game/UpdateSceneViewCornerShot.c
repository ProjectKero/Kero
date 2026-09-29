#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/CornerShot.h"
#include "game/PsVec.h"
#include "game/SceneCamera.h"
#include "game/SceneViewConstants.h"
#include "game/UnitAxes.h"
#include "game/UpdateSceneViewCornerShot.h"
#include "game/Vec3NormalizeH.h"

/**
 * @note Address: 0x80082ECC
 * @note Size: 0x1DC
 * @note Match: 100% (fuzzy)
 *
 * Camera mode 11 (entry 11 of the status table): puts the eye at the corner
 * shot's base point, raised by its spread when the corner index is below 4
 * and moved out by the spread in x and z to the corner the index picks
 * (x+ z-, x+ z+, x- z-, x- z-), then eases the look target toward the
 * followed actor and re-aims the camera, Y axis up.
 */
void UpdateSceneViewCornerShot(SceneView *view, f32 dt) {
    Actor *target = view->followTarget;
    Vec eye;
    Vec dir;
    Vec goal;
    f32 speed;
    f32 step;
    f32 spread;

    if (target != NULL) {
        spread = g_cornerShot.spread;
        eye = g_cornerShot.base;
        if (g_cornerShot.corner <= 3) {
            eye.y = eye.y + spread;
        }
        switch (g_cornerShot.corner % 4) {
        case 0:
            eye.x = eye.x + spread;
            eye.z = eye.z - spread;
            break;
        case 1:
            eye.x = eye.x + spread;
            eye.z = eye.z + spread;
            break;
        case 2:
            eye.x = eye.x - spread;
            eye.z = eye.z - spread;
            break;
        case 3:
            eye.x = eye.x - spread;
            eye.z = eye.z - spread;
            break;
        }
        view->camera.eye = eye;
        AddVec(&goal, &target->pos, &view->targetOffset);
        SubVec(&dir, &goal, &view->lookTarget);
        speed = kSceneViewCatchUpRate * NormalizeVec3(&dir);
        step = speed * dt;
        ScaleAddVec(&view->lookTarget, &dir, step, &view->lookTarget);
        SetSceneCameraLookAt(&view->camera, &view->camera.eye, &view->lookTarget, &g_unitAxes[1]);
    }
}
