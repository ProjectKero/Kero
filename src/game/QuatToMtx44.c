#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/QuatToMtx44.h"
#include "game/fn_80143340.h"
#include "game/SharedConstants.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x8014323C
 * @note Size: 0x104
 *
 * Converts the unit quaternion `quat` ({x, y, z, w}) into the rotation
 * matrix `dst` (row-vector convention, as ConcatMtx44):
 *
 *   dst[0] = { 1-2(y^2+z^2),  2(xy+wz),     2(zx-wy),     0 }
 *   dst[1] = { 2(xy-wz),      1-2(x^2+z^2), 2(yz+wx),     0 }
 *   dst[2] = { 2(zx+wy),      2(yz-wx),     1-2(x^2+y^2), 0 }
 *   dst[3] = { 0,             0,            0,            1 }
 *
 * 1, 2 and 0 come from the shared .sdata math constants.
 *
 * NonMatching: register numbering only (`one` and `two` swap f8/f9).
 */
void QuatToMtx44(Mtx44 dst, f32 *quat) {
    f32 x = quat[0];
    f32 y = quat[1];
    f32 z = quat[2];
    f32 w = quat[3];
    f32 xx = x * x, yy = y * y, zz = z * z;
    f32 xy = x * y, zx = z * x, yz = y * z;
    f32 wx = w * x, wy = w * y, wz = w * z;
    f32 one = kFloatOne;
    f32 two = kMathTwo;
    f32 zero = lbl_8029C898;

    dst[0][0] = one - two * (yy + zz);
    dst[0][1] = two * (xy + wz);
    dst[0][2] = two * (zx - wy);

    dst[1][0] = two * (xy - wz);
    dst[1][1] = one - two * (xx + zz);
    dst[1][2] = two * (yz + wx);

    dst[2][0] = two * (zx + wy);
    dst[2][1] = two * (yz - wx);
    dst[2][2] = one - two * (xx + yy);

    dst[0][3] = dst[1][3] = dst[2][3] = zero;
    dst[3][0] = dst[3][1] = dst[3][2] = zero;
    dst[3][3] = one;
}

/* Still-undecompiled callee - real signature confirmed via ground-truth
 * disasm at this file's own call site: 2 output pointers (r3/r4) are set
 * up BEFORE the call and read back immediately after, while a single
 * float (angle*0.5) is passed in f1 - a classic "write sin/cos of the
 * input angle into *outA/*outB" (sincos-style) helper. */
extern void fn_801408F4(f32 halfAngle, f32 *outSin, f32 *outCos);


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
 * UpdateCourseSelectPlanetTilt.c) both pass a 4-float axis+angle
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
    f32 halfAngle = *(f32 *) ((u8 *) axisAngle + 0xc) * kHalf;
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
