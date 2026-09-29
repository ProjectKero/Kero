#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/fabsf.h"
#include "game/PsVec.h"
#include "game/SceneCamera.h"
#include "game/UnitAxes.h"
#include "game/UpdateSceneViewFacingUp.h"
#include "game/Vec3NormalizeH.h"

extern const f32 kZeroInitDefault; /* 0.0f */

/**
 * @note Address: 0x800BE088
 * @note Size: 0xF4
 * @note Match: 100% (fuzzy)
 *
 * Camera mode 7 (entry 7 of the status table): puts the eye at the followed
 * actor's position plus the target offset, plus `sideAxis` scaled by the
 * `sideDistance`, then looks at the actor's position with a horizontal
 * up vector: the actor's second row when its facing is not nearly parallel
 * to the world up axis, its facing row otherwise.
 *
 * NonMatching only for the 0.9999999 literal, which lives in another
 * translation unit's .sdata2 pool in retail.
 */
void UpdateSceneViewFacingUp(SceneView *view, f32 dt) {
    Actor *target = view->followTarget;
    Vec up;

    AddVec(&up, &target->pos, &view->targetOffset);
    ScaleAddVec(&view->camera.eye, &view->sideAxis, view->sideDistance, &up);

    if (fabsf(DotVec(&g_unitAxes[1], &target->rot[2])) > 0.9999999f) {
        up.x = target->rot[1].x;
        up.y = kZeroInitDefault;
        up.z = target->rot[1].z;
    } else {
        up.x = target->rot[2].x;
        up.y = kZeroInitDefault;
        up.z = target->rot[2].z;
    }
    NormalizeVec3(&up);
    SetSceneCameraLookAt(&view->camera, &view->camera.eye, &target->pos, &up);
}
