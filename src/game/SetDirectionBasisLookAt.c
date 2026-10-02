#include <dolphin/types.h>
#include "game/MtxConstants.h"
#include "game/SharedConstants.h"
#include <dolphin/mtx.h>
#include "game/ComputeDistanceHelpers.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/PsVec.h"
#include "game/SetDirectionBasisLookAt.h"


/**
 * @note Address: 0x80141AB8
 * @note Size: 0x218
 * @note Match: 100.00% (fuzzy)
 *
 * SetSceneCameraLookAt's twin for a DirectionBasis: `basis->dir` becomes
 * the unit direction from `eye` to `target`, `basis->up` the part of `up`
 * perpendicular to it, normalized (falling back to the Y axis, then the Z
 * axis, when `up` is parallel to it), and `basis->right` their cross
 * product. Returns FALSE and leaves `basis` alone when `eye` and `target`
 * coincide or no perpendicular is found.
 *
 * NonMatching: register numbering only (in the third fallback's temporaries).
 */
BOOL SetDirectionBasisLookAt(DirectionBasis *basis, Vec *eye, Vec *target, Vec *up) {
    Vec forward;
    Vec side;
    Vec axis;
    f32 length;
    f32 dot;

    if (ComputeNormalizedDelta(&forward, eye, target) < lbl_802A0094) {
        return FALSE;
    }
    dot = DotVec(up, &forward);
    ScaleAddVec(&side, &forward, -dot, up);
    if (lbl_802A0094 > (length = ComputeDistance3D(&side.x))) {
        axis.x = kMtxZero;
        axis.y = kMtxOne;
        axis.z = kMtxZero;
        ScaleAddVec(&side, &forward, -forward.y, &axis);
        if (lbl_802A0094 > (length = ComputeDistance3D(&side.x))) {
            axis.y = axis.x = kMtxZero;
            axis.z = kMtxOne;
            ScaleAddVec(&side, &forward, -forward.y, &axis);
            if (lbl_802A0094 > (length = ComputeDistance3D(&side.x))) {
                return FALSE;
            }
        }
    }
    ScaleVec(&basis->up, &side, kMtxOne / length);
    CrossVec(&basis->up, &forward, &basis->right);
    basis->dir.x = forward.x;
    basis->dir.y = forward.y;
    basis->dir.z = forward.z;
    return TRUE;
}
