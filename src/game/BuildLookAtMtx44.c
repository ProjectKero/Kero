#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ComputeDistanceHelpers.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/MtxConstants.h"
#include "game/PsVec.h"
#include "game/BuildLookAtMtx44.h"

extern const f32 lbl_802A0094; /* 1e-7: shortest usable direction */

/**
 * @note Address: 0x80141CD0
 * @note Size: 0x2D0
 *
 * Builds a view matrix at `eye` facing `target`: the unit forward
 * direction, `up` made perpendicular to it (falling back to the Y axis,
 * then the Z axis, when `up` is parallel to forward), and right = up x
 * forward go down the columns of the rotation, with the eye's negated
 * projections onto them in row 3. Returns FALSE, leaving `m` untouched, if
 * eye and target coincide or no usable up is found. The Z fallback
 * subtracts forward scaled by its y component, as the Y fallback does.
 *
 * NonMatching: register numbering only.
 */
BOOL BuildLookAtMtx44(Mtx44 m, Vec *eye, Vec *target, Vec *up) {
    Vec forward;
    Vec upPerp;
    Vec right;
    Vec axis;
    f32 length;
    f32 inv;

    if (ComputeNormalizedDelta(&forward, eye, target) < lbl_802A0094) {
        return FALSE;
    }
    ScaleAddVec(&upPerp, &forward, -DotVec(up, &forward), up);
    length = ComputeDistance3D(&upPerp.x);
    if (lbl_802A0094 > length) {
        axis.z = kMtxZero;
        axis.x = kMtxZero;
        axis.y = kMtxOne;
        ScaleAddVec(&upPerp, &forward, -forward.y, &axis);
        length = ComputeDistance3D(&upPerp.x);
        if (lbl_802A0094 > length) {
            axis.z = kMtxOne;
            axis.x = kMtxZero;
            axis.y = kMtxZero;
            ScaleAddVec(&upPerp, &forward, -forward.y, &axis);
            length = ComputeDistance3D(&upPerp.x);
            if (lbl_802A0094 > length) {
                return FALSE;
            }
        }
    }

    inv = kMtxOne / length;
    ScaleVec(&upPerp, &upPerp, inv);
    CrossVec(&upPerp, &forward, &right);

    m[0][0] = right.x;
    m[1][0] = right.y;
    m[2][0] = right.z;
    m[0][1] = upPerp.x;
    m[1][1] = upPerp.y;
    m[2][1] = upPerp.z;
    m[0][2] = forward.x;
    m[1][2] = forward.y;
    m[2][2] = forward.z;
    m[2][3] = kMtxZero;
    m[1][3] = kMtxZero;
    m[0][3] = kMtxZero;
    m[3][3] = kMtxOne;
    m[3][0] = -DotVec(eye, &right);
    m[3][1] = -DotVec(eye, &upPerp);
    m[3][2] = -DotVec(eye, &forward);
    return TRUE;
}
