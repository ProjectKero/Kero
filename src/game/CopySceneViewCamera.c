#include <dolphin/types.h>
#include "game/CopySceneViewCamera.h"
#include "game/SceneCamera.h"
#include "game/UnitAxes.h"

/**
 * @note Address: 0x800BEB8C
 * @note Size: 0xC4
 * @note Match: 100% (fuzzy)
 *
 * Gives `dst` the camera (eye and axes) and the look target of `src`, starts
 * its follow point (lookTargetStart) at `src`'s eye, and re-aims the camera
 * at the look target with the Y axis up. Called when an active view hands
 * its camera over to another player's view.
 */
void CopySceneViewCamera(SceneView *dst, SceneView *src) {
    dst->camera.eye = src->camera.eye;
    dst->camera.right = src->camera.right;
    dst->camera.up = src->camera.up;
    dst->camera.forward = src->camera.forward;
    dst->lookTarget = src->lookTarget;
    dst->lookTargetStart = src->camera.eye;
    SetSceneCameraLookAt(&dst->camera, &dst->camera.eye, &dst->lookTarget, &g_unitAxes[1]);
}
