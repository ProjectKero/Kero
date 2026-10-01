#include <dolphin/types.h>
#include "game/JitteredWaves.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"
#include "game/UnitAxes.h"
#include "game/UpdateSceneViewShake.h"
#include "game/fabsf.h"

/**
 * @note Address: 0x80083CC0
 * @note Size: 0x198
 * @note Match: 99.08% (fuzzy)
 *
 * Camera mode 12 (entry 12 of the status table): looks at the look target
 * from the fixed eye in unk350, moved along the camera's right and up axes
 * by triangle waves of the scene time (ten cycles per five seconds, phased
 * by the eye's own x and y) scaled by the two amplitudes and a fade. The
 * fade runs over `shakeDuration` seconds (up for a negative one, down for a
 * positive one; zero holds it at full) and the shake stops once
 * `shakeElapsed` has passed it.
 *
 * NonMatching: register numbering only (retail holds the duration and the
 * elapsed time in f3 and f2, here it is the other way round) and the order
 * of two paired loads inside the inlined ScaleAddVec.
 */
void UpdateSceneViewShake(SceneView *view, f32 dt) {
    Scene *scene = g_scene;
    Vec eye;
    f32 shakeRight;
    f32 shakeUp;
    f32 fade;

    eye = view->unk350;
    if (view->shakeElapsed < fabsf(view->shakeDuration)) {
        if (0.0f == view->shakeDuration) {
            fade = 1.0f;
        } else {
            view->shakeElapsed = view->shakeElapsed + dt;
            if (view->shakeDuration < 0.0) {
                fade = view->shakeElapsed / fabsf(view->shakeDuration);
            } else {
                fade = 1.0f - view->shakeElapsed / fabsf(view->shakeDuration);
            }
        }
        shakeRight = fade * (view->shakeRightAmp * SampleJitteredTriangleWave(10.0f * scene->elapsedTime + view->unk350.x, 0.0f, 0.0f, 0.0f));
        ScaleAddVec(&eye, &view->camera.right, shakeRight, &eye);
        shakeUp = fade * (view->shakeUpAmp * SampleJitteredTriangleWave(10.0f * scene->elapsedTime + view->unk350.y, 0.0f, 0.0f, 0.0f));
        ScaleAddVec(&eye, &view->camera.up, shakeUp, &eye);
    }
    SetSceneCameraLookAt(&view->camera, &eye, &view->lookTarget, &g_unitAxes[1]);
}
