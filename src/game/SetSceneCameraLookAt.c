#include <dolphin/types.h>
#include "game/ComputeDistanceHelpers.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/SetSceneCameraLookAt.h"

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
 * NonMatching: the up-vector projection allocates f0-f5 differently
 * (21 instructions).
 */
BOOL SetSceneCameraLookAt(SceneCamera *camera, Vec *eye, Vec *target, Vec *up) {
    Vec forward;
    Vec side;
    Vec axis;
    f32 length;

    if (ComputeNormalizedDelta(&forward.x, &eye->x, &target->x) < lbl_8029FD94) {
        return FALSE;
    }
    ScaleAddVec(&side, &forward, -DotVec(up, &forward), up);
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
    ScaleVec(&camera->unk18, &side, lbl_8029FD80 / length);
    CrossVec(&camera->unk18, &forward, &camera->unk0C);
    camera->unk24.x = forward.x;
    camera->unk24.y = forward.y;
    camera->unk24.z = forward.z;
    return TRUE;
}
