#include <dolphin/types.h>
#include "game/ComputeDistanceHelpers.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/SceneCamera.h"

extern const f32 lbl_8029FD80; /* 1.0f */
extern const f32 lbl_8029FD90; /* 0.0f */
extern const f32 lbl_8029FD94; /* shortest usable vector length */

/**
 * @note Address: 0x8012CEC0
 * @note Size: 0x218
 *
 * Points `camera` from `eye` at `target`: forward is the direction between
 * them, up is `up` with its forward component removed, and right is
 * up x forward. If `up` is (nearly) parallel to forward, the world Y axis
 * and then the Z axis stand in for it (both projected with forward's Y
 * component, as retail does). Returns FALSE without touching the camera if
 * `eye` and `target` coincide or no usable up vector is found. The eye
 * position itself is left for the caller.
 *
 * NonMatching: the two fallback projections load and allocate their
 * operands differently (9 instructions). Tried 3 register-tiebreak
 * levers (axis field-assignment reorder, tightest-scope rescoping of
 * `axis` per nested if, and combinations) - all no-op or regressed
 * (rescoping alone: 9->31 mismatches). Confirmed permuter territory,
 * not chased further this pass.
 */
BOOL SetSceneCameraLookAt(SceneCamera *camera, Vec *eye, Vec *target, Vec *up) {
    Vec forward;
    Vec side;
    Vec axis;
    f32 length;
    f32 dot;

    if (ComputeNormalizedDelta(&forward.x, &eye->x, &target->x) < lbl_8029FD94) {
        return FALSE;
    }
    dot = DotVec(up, &forward);
    ScaleAddVec(&side, &forward, -dot, up);
    if (lbl_8029FD94 > (length = ComputeDistance3D(&side.x))) {
        axis.x = lbl_8029FD90;
        axis.y = lbl_8029FD80;
        axis.z = lbl_8029FD90;
        ScaleAddVec(&side, &forward, -forward.y, &axis);
        if (lbl_8029FD94 > (length = ComputeDistance3D(&side.x))) {
            axis.x = lbl_8029FD90;
            axis.y = lbl_8029FD90;
            axis.z = lbl_8029FD80;
            ScaleAddVec(&side, &forward, -forward.y, &axis);
            if (lbl_8029FD94 > (length = ComputeDistance3D(&side.x))) {
                return FALSE;
            }
        }
    }
    ScaleVec(&camera->up, &side, lbl_8029FD80 / length);
    CrossVec(&camera->up, &forward, &camera->right);
    camera->forward.x = forward.x;
    camera->forward.y = forward.y;
    camera->forward.z = forward.z;
    return TRUE;
}

/**
 * @note Address: 0x8012D0D8
 * @note Size: 0xC8
 *
 * Rotates the view's camera-space clip planes into world space (offset
 * by the eye) and clears its focus.
 */
void UpdateSceneViewPlanes(SceneView *view) {
    Plane *src = view->cameraPlanes;
    Plane *dst = view->planes;
    s32 i;

    view->focusActive = 0;
    for (i = 0; i < 6; i++) {
        dst->normal.x = src->normal.x * view->camera.right.x + src->normal.y * view->camera.up.x +
                        src->normal.z * view->camera.forward.x;
        dst->normal.y = src->normal.x * view->camera.right.y + src->normal.y * view->camera.up.y +
                        src->normal.z * view->camera.forward.y;
        dst->normal.z = src->normal.x * view->camera.right.z + src->normal.y * view->camera.up.z +
                        src->normal.z * view->camera.forward.z;
        dst->d = src->d - DotVec(&dst->normal, &view->camera.eye);
        src++;
        dst++;
    }
}

/**
 * @note Address: 0x8012D1A0
 * @note Size: 0xD4
 *
 * Writes the camera's view matrix (world to camera space, columns right,
 * up and forward) into `out` and returns it.
 */
MtxPtr BuildCameraViewMtx(SceneCamera *camera, Mtx44 out) {
    out[0][0] = camera->right.x;
    out[0][1] = camera->up.x;
    out[0][2] = camera->forward.x;
    out[0][3] = lbl_8029FD90;
    out[1][0] = camera->right.y;
    out[1][1] = camera->up.y;
    out[1][2] = camera->forward.y;
    out[1][3] = lbl_8029FD90;
    out[2][0] = camera->right.z;
    out[2][1] = camera->up.z;
    out[2][2] = camera->forward.z;
    out[2][3] = lbl_8029FD90;
    out[3][0] = -DotVec(&camera->eye, &camera->right);
    out[3][1] = -DotVec(&camera->eye, &camera->up);
    out[3][2] = -DotVec(&camera->eye, &camera->forward);
    out[3][3] = lbl_8029FD80;
    return out;
}
