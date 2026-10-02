#include <dolphin/types.h>
#include "game/BuildReflectionMtx.h"
#include "game/MtxConstants.h"
#include "game/SharedConstants.h"
#include <dolphin/mtx.h>
#include "game/ComputeDistanceHelpers.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/PsVec.h"
#include "game/SetDirectionBasisLookAt.h"
#include "game/BuildLookAtMtx44.h"
#include "game/Mtx44Identity.h"
#include "game/SinCosPoly.h"
#include "game/BuildRotationMatrices.h"

/**
 * @note Address: 0x801419A8
 * @note Size: 0x110
 * @note Match: 96.84% (fuzzy)
 *
 * Builds the matrix reflecting points through `plane` (a unit normal and
 * d): I - 2 n n^T in the upper 3x3, -2 d n in the translation row.
 *
 * NonMatching: register numbering only (retail loads each product's first
 * factor into f3 and the second into f2; ours swaps them).
 */
void BuildReflectionMtx(AlignedMtx44 *out, f32 *plane) {
    out->m[0][0] = kMtxOne + kMtxMinusTwo * plane[0] * plane[0];
    out->m[0][1] = kMtxMinusTwo * plane[1] * plane[0];
    out->m[0][2] = kMtxMinusTwo * plane[2] * plane[0];
    out->m[0][3] = kMtxZero;
    out->m[1][0] = kMtxMinusTwo * plane[0] * plane[1];
    out->m[1][1] = kMtxOne + kMtxMinusTwo * plane[1] * plane[1];
    out->m[1][2] = kMtxMinusTwo * plane[2] * plane[1];
    out->m[1][3] = kMtxZero;
    out->m[2][0] = kMtxMinusTwo * plane[0] * plane[2];
    out->m[2][1] = kMtxMinusTwo * plane[1] * plane[2];
    out->m[2][2] = kMtxOne + kMtxMinusTwo * plane[2] * plane[2];
    out->m[2][3] = kMtxZero;
    out->m[3][0] = kMtxMinusTwo * plane[0] * plane[3];
    out->m[3][1] = kMtxMinusTwo * plane[1] * plane[3];
    out->m[3][2] = kMtxMinusTwo * plane[2] * plane[3];
    out->m[3][3] = kMtxOne;
}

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

/* FUSED 2026-09-10: absorbed game/AxisAngleToMtx44.c (AxisAngleToMtx44 +
 * InverseAffineMtx44 below) - real address ranges are exactly contiguous
 * (0x80141FA0-0x80142474-0x80142768), so this whole file, plus those 2
 * functions, were almost certainly one retail translation unit. Every
 * function individually re-verified raw_bytes_match-identical to its
 * pre-merge baseline. */

/**
 * @note Address: 0x80141FA0
 * @note Size: 0xE0
 * @note Match: 100% (fuzzy)
 *
 * Builds the rotation about X by `xAngle` followed by the rotation about
 * Y by `yAngle` (RotXToMtx44 times RotYToMtx44, row vectors).
 */
void *RotXYToMtx44(Mtx44 dst, f32 xAngle, f32 yAngle) {
    f32 sx;
    f32 cx;
    f32 sy;
    f32 cy;

    Mtx44Identity(dst);
    SinCosPoly(&sx, &cx, xAngle);
    SinCosPoly(&sy, &cy, yAngle);

    dst[0][0] = cy;
    dst[0][2] = -sy;
    dst[1][0] = sx * sy;
    dst[1][1] = cx;
    dst[1][2] = sx * cy;
    dst[2][0] = cx * sy;
    dst[2][1] = -sx;
    dst[2][2] = cx * cy;

    return dst;
}

/**
 * @note Address: 0x80142080
 * @note Size: 0x78
 * @note Match: 100% (fuzzy)
 *
 * Single-axis rotation matrix builder: fills the standard Z-axis
 * (XY-plane) rotation submatrix (`dst[0][0]=cos, dst[0][1]=sin,
 * dst[1][0]=-sin, dst[1][1]=cos`) on top of an identity matrix.
 */
void *RotZToMtx44(Mtx44 dst, f32 angle) {
    f32 s;
    f32 c;

    Mtx44Identity(dst);
    SinCosPoly(&s, &c, angle);

    dst[0][0] = c;
    dst[0][1] = s;
    dst[1][0] = -s;
    dst[1][1] = c;

    return dst;
}

/**
 * @note Address: 0x801420F8
 * @note Size: 0x78
 * @note Match: 100% (fuzzy)
 *
 * Sibling of RotZToMtx44 above (retail-contiguous, immediately
 * following it): single-axis rotation matrix builder for the standard
 * Y-axis (XZ-plane) rotation submatrix (`dst[0][0]=cos,
 * dst[0][2]=-sin, dst[2][0]=sin, dst[2][2]=cos`).
 */
void *RotYToMtx44(Mtx44 dst, f32 angle) {
    f32 s;
    f32 c;

    Mtx44Identity(dst);
    SinCosPoly(&s, &c, angle);

    dst[0][0] = c;
    dst[0][2] = -s;
    dst[2][0] = s;
    dst[2][2] = c;

    return dst;
}

/**
 * @note Address: 0x80142170
 * @note Size: 0x78
 * @note Match: 100% (fuzzy)
 *
 * Sibling of RotYToMtx44 above (retail-contiguous, immediately
 * following it): single-axis rotation matrix builder for the standard
 * X-axis (YZ-plane) rotation submatrix (`dst[1][1]=cos,
 * dst[1][2]=sin, dst[2][1]=-sin, dst[2][2]=cos`).
 */
void *RotXToMtx44(Mtx44 dst, f32 angle) {
    f32 s;
    f32 c;

    Mtx44Identity(dst);
    SinCosPoly(&s, &c, angle);

    dst[1][1] = c;
    dst[1][2] = s;
    dst[2][1] = -s;
    dst[2][2] = c;

    return dst;
}

/**
 * @note Address: 0x801421E8
 * @note Size: 0x148
 *
 * Builds the rotation matrix that turns by `zAngle` about Z, then
 * `xAngle` about X, then `yAngle` about Y (row vectors: RotZ * RotX *
 * RotY), with a zero translation.
 *
 * NonMatching: register numbering only (float registers in the 9-cell fill).
 */
void *RotZXYToMtx44(Mtx44 dst, f32 xAngle, f32 yAngle, f32 zAngle) {
    f32 c1, s1, c2, s2, c3, s3;
    f32 s2s3, c2s3, c2c3, s2c3;
    f32 negC2s3, negS2c3;
    f32 zero, one;

    SinCosPoly(&s1, &c1, xAngle);
    SinCosPoly(&s2, &c2, yAngle);
    SinCosPoly(&s3, &c3, zAngle);

    s2s3 = s2 * s3;
    c2s3 = c2 * s3;
    c2c3 = c2 * c3;
    s2c3 = s2 * c3;
    negC2s3 = -c2s3;
    zero = kMtxZero;
    negS2c3 = -s2c3;
    one = kMtxOne;

    dst[0][0] = s1 * s2s3 + c2c3;
    dst[1][0] = s1 * s2c3 + negC2s3;
    dst[2][0] = c1 * s2;
    dst[0][1] = c1 * s3;
    dst[1][1] = c1 * c3;
    dst[2][1] = -s1;
    dst[0][2] = s1 * c2s3 + negS2c3;
    dst[1][2] = s1 * c2c3 + s2s3;
    dst[2][2] = c1 * c2;

    dst[0][3] = dst[1][3] = dst[2][3] = dst[3][0] = dst[3][1] = dst[3][2] = zero;
    dst[3][3] = one;

    return dst;
}

/**
 * @note Address: 0x80142330
 * @note Size: 0x144
 *
 * Builds the rotation matrix that turns by `yAngle` about Y, then
 * `xAngle` about X, then `zAngle` about Z (row vectors: RotY * RotX *
 * RotZ), with a zero translation.
 *
 * NonMatching: register numbering only (float registers in the 9-cell fill).
 */
void *RotYXZToMtx44(Mtx44 dst, f32 xAngle, f32 yAngle, f32 zAngle) {
    f32 c1, s1, c2, s2, c3, s3;
    f32 s2s3, c2s3, c2c3, s2c3;
    f32 zero, one;

    SinCosPoly(&s1, &c1, xAngle);
    SinCosPoly(&s2, &c2, yAngle);
    SinCosPoly(&s3, &c3, zAngle);

    s2s3 = s2 * s3;
    c2s3 = c2 * s3;
    c2c3 = c2 * c3;
    s2c3 = s2 * c3;
    zero = kMtxZero;
    one = kMtxOne;

    dst[0][0] = c2c3 - s1 * s2s3;
    dst[0][1] = s1 * s2c3 + c2s3;
    dst[0][2] = -c1 * s2;
    dst[1][0] = -c1 * s3;
    dst[1][1] = c1 * c3;
    dst[1][2] = s1;
    dst[2][0] = s1 * c2s3 + s2c3;
    dst[2][1] = s2s3 - s1 * c2c3;
    dst[2][2] = c1 * c2;

    dst[0][3] = dst[1][3] = dst[2][3] = dst[3][0] = dst[3][1] = dst[3][2] = zero;
    dst[3][3] = one;

    return dst;
}

/**
 * @note Address: 0x80142474
 * @note Size: 0x108
 *
 * Builds the rotation of `angle` radians about the unit `axis` (the
 * standard axis-angle matrix) into `dst` and returns `dst`.
 *
 * NonMatching: register numbering only (the axis components trade f5/f8).
 */
Mtx44Ptr AxisAngleToMtx44(Mtx44 dst, Vec *axis, f32 angle) {
    f32 c, s, t;
    f32 txy, tzx, tyz;
    f32 xx, xy, zx, ys, zs, yz, xs;

    SinCosPoly(&s, &c, angle);
    xx = axis->x * axis->x;
    xy = axis->x * axis->y;
    zx = axis->z * axis->x;
    zs = axis->z * s;
    t = kMtxOne - c;
    ys = axis->y * s;
    yz = axis->y * axis->z;
    txy = t * xy;
    tyz = t * yz;
    xs = axis->x * s;
    tzx = t * zx;
    dst[0][0] = t * xx + c;
    dst[0][1] = txy + zs;
    dst[0][2] = tzx - ys;
    dst[1][0] = txy - zs;
    dst[1][1] = t * (axis->y * axis->y) + c;
    dst[1][2] = tyz + xs;
    dst[2][0] = tzx + ys;
    dst[2][1] = tyz - xs;
    dst[2][2] = t * (axis->z * axis->z) + c;
    dst[3][2] = kMtxZero;
    dst[3][1] = kMtxZero;
    dst[3][0] = kMtxZero;
    dst[2][3] = kMtxZero;
    dst[1][3] = kMtxZero;
    dst[0][3] = kMtxZero;
    dst[3][3] = kMtxOne;
    return dst;
}

/**
 * @note Address: 0x8014257C
 * @note Size: 0x1EC
 * @note Match: 100% (fuzzy)
 *
 * Inverts an affine row-vector transform matrix (rotation/scale in rows
 * 0-2, translation in row 3, implicit column 3 = (0,0,0,1)): computes
 * the cofactor/determinant inverse of the upper-left 3x3 block, then
 * the new translation row as -(t . R^-1). Plain scalar FPU code (a
 * real fdivs), NOT the SDK's PSMTXInverse. Called from
 * game/RenderPipeline.c's FlushChannelState to build the camera
 * view matrix, and from game/LevelStateUpdate.c's UpdateLevelState for
 * its billboard-camera-rect block.
 */
void InverseAffineMtx44(Mtx44 dst, Mtx44 src) {
    f32 zero, one;
    f32 m12, negInvDet, m20, invDet, m22, m11, cof00, m21, m10;

    m20 = src[2][0];
    m12 = src[1][2];
    m21 = src[2][1];
    m10 = src[1][0];
    m22 = src[2][2];
    m11 = src[1][1];
    cof00 = (m11 * m22) - (m12 * m21);
    one = kMtxOne;
    zero = kMtxZero;
    invDet = one
        / ((src[0][2] * ((m10 * m21) - (m11 * m20)))
           + ((src[0][0] * cof00) - (src[0][1] * ((m10 * m22) - (m12 * m20)))));
    negInvDet = -invDet;

    dst[0][0] = invDet * cof00;
    dst[0][1] = negInvDet * ((src[0][1] * src[2][2]) - (src[0][2] * src[2][1]));
    dst[0][2] = invDet * ((src[0][1] * src[1][2]) - (src[0][2] * src[1][1]));
    dst[0][3] = zero;

    dst[1][0] = negInvDet * ((src[1][0] * src[2][2]) - (src[1][2] * src[2][0]));
    dst[1][1] = invDet * ((src[0][0] * src[2][2]) - (src[0][2] * src[2][0]));
    dst[1][2] = negInvDet * ((src[0][0] * src[1][2]) - (src[0][2] * src[1][0]));
    dst[1][3] = zero;

    dst[2][0] = invDet * ((src[1][0] * src[2][1]) - (src[1][1] * src[2][0]));
    dst[2][1] = negInvDet * ((src[0][0] * src[2][1]) - (src[0][1] * src[2][0]));
    dst[2][2] = invDet * ((src[0][0] * src[1][1]) - (src[0][1] * src[1][0]));
    dst[2][3] = zero;

    dst[3][0] = -((src[3][2] * dst[2][0]) + ((src[3][0] * dst[0][0]) + (src[3][1] * dst[1][0])));
    dst[3][1] = -((src[3][2] * dst[2][1]) + ((src[3][0] * dst[0][1]) + (src[3][1] * dst[1][1])));
    dst[3][2] = -((src[3][2] * dst[2][2]) + ((src[3][0] * dst[0][2]) + (src[3][1] * dst[1][2])));
    dst[3][3] = one;
}
