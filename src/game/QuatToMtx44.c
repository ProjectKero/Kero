#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/QuatToMtx44.h"
#include "game/fn_80143340.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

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

/* Still-undecompiled callee - real signature confirmed via ground-truth
 * disasm at this file's own call site: 2 output pointers (r3/r4) are set
 * up BEFORE the call and read back immediately after, while a single
 * float (angle*0.5) is passed in f1 - a classic "write sin/cos of the
 * input angle into *outA/*outB" (sincos-style) helper. */
extern void fn_801408F4(f32 halfAngle, f32 *outSin, f32 *outCos);

extern f32 lbl_8029BFD8; /* 0.5f - the half-angle scale for a sin/cos pair */

/**
 * @note Address: 0x80143340
 * @note Size: 0x74
 * @note Match: 68.28% (fuzzy)
 *
 * Builds a quaternion (dest[0..3]) from an axis-angle Vec4 (axisAngle):
 * `dest.xyz = axisAngle.xyz * sin(axisAngle.w * 0.5)`,
 * `dest.w = cos(axisAngle.w * 0.5)` - the standard axis-angle-to-
 * quaternion formula. Was previously unclaimed, address-contiguous
 * right after this file's own QuatToMtx44 - confirmed 2 real callers
 * (game/ActorEventHandlerCluster_80029198.c/game/
 * MaybeUpdateCourseSelectPlanetTilt.c) both pass a 4-float axis+angle
 * vector as `axisAngle`, and both destinations are read back elsewhere
 * as quaternion-shaped data. Real struct/field names unconfirmed - kept
 * as raw offsets (only this function's own generic "4th component is
 * the angle" shape is confirmed, not any wider struct).
 *
 * The float multiply (`axisAngle.w * 0.5`) has to happen before the
 * `fn_801408F4` call and use the same physical register order retail's
 * own scheduler picked - hand-transcribed as a real paired-single asm
 * island (matching this project's own ps_math_asm_blocks convention)
 * rather than derived scalar C, since m2c can't decode the paired-single
 * merge/store tail either.
 */
void fn_80143340(register void *dest, register f32 *axisAngle) {
    f32 halfAngle = *(f32 *) ((u8 *) axisAngle + 0xc) * lbl_8029BFD8;
    f32 sinHalf, cosHalf;
    register f32 *pSinHalf = &sinHalf;
    register f32 *pCosHalf = &cosHalf;

    fn_801408F4(halfAngle, &sinHalf, &cosHalf);

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l   f2, 8(axisAngle), 1, 0
        psq_l   f1, 0(axisAngle), 0, 0
        lfs     f0, 0(pSinHalf)
        ps_mul  f2, f2, f0
        lfs     f3, 0(pCosHalf)
        ps_mul  f1, f1, f0
        ps_merge00 f2, f2, f3
        psq_st  f1, 0(dest), 0, 0
        psq_st  f2, 8(dest), 0, 0
    }
#endif // clang-format on
}
