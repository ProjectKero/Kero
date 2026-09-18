#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/QuatToMtx44.h"

extern f32 lbl_8029C898; /* .sbss float, always runtime-zero - the matrix's own
                           * column-3/row-3 "no translation" fill value, same
                           * shared symbol game/QuatSlerp.c uses as its own
                           * zero-compare threshold. */

/**
 * @note Address: 0x8014323C
 * @note Size: 0x104
 * @note Match: 65.06% (fuzzy)
 *
 * Converts a unit quaternion `quat` (`{x,y,z,w}`, same layout QuatSlerp
 * reads/writes) into a 4x4 pure-rotation matrix `dst`, using the standard
 * quaternion-to-matrix formula (row-vector convention, same as
 * game/AxisAngleToMtx44.c's own Rodrigues-formula matrix and
 * game/MtxRowConcat.c's fn_801402A8):
 *
 *   dst[0] = { 1-2(y^2+z^2),  2(xy+wz),     2(zx-wy),     0 }
 *   dst[1] = { 2(xy-wz),      1-2(x^2+z^2), 2(yz+wx),     0 }
 *   dst[2] = { 2(zx+wy),      2(yz-wx),     1-2(x^2+y^2), 0 }
 *   dst[3] = { 0,             0,            0,            1 }
 *
 * No branches, no calls - straight-line paired-scalar arithmetic in retail
 * (this reproduces the same result via plain scalar math, not proven
 * byte-identical). Called unconditionally from
 * game/MaybeEvaluateAnimChannel.c as `QuatToMtx44(trackData+0x10, rot)`,
 * where `rot` is either the raw (un-interpolated) keyframe quaternion - the
 * hold-past-the-end and no-keyframe-data cases - or QuatSlerp's own blended
 * output - the normal interpolation case.
 */
void QuatToMtx44(Mtx44 dst, f32 *quat) {
    f32 x = quat[0];
    f32 y = quat[1];
    f32 z = quat[2];
    f32 w = quat[3];
    f32 xx = x * x, yy = y * y, zz = z * z;
    f32 xy = x * y, zx = z * x, yz = y * z;
    f32 wx = w * x, wy = w * y, wz = w * z;

    dst[0][0] = 1.0f - 2.0f * (yy + zz);
    dst[0][1] = 2.0f * (xy + wz);
    dst[0][2] = 2.0f * (zx - wy);
    dst[0][3] = lbl_8029C898;

    dst[1][0] = 2.0f * (xy - wz);
    dst[1][1] = 1.0f - 2.0f * (xx + zz);
    dst[1][2] = 2.0f * (yz + wx);
    dst[1][3] = lbl_8029C898;

    dst[2][0] = 2.0f * (zx + wy);
    dst[2][1] = 2.0f * (yz - wx);
    dst[2][2] = 1.0f - 2.0f * (xx + yy);
    dst[2][3] = lbl_8029C898;

    dst[3][0] = lbl_8029C898;
    dst[3][1] = lbl_8029C898;
    dst[3][2] = lbl_8029C898;
    dst[3][3] = 1.0f;
}
