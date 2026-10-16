#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/QuatToMtx44.h"
#include "game/SharedConstants.h"
#include "game/Mtx44Identity.h"
#include "game/BlizzardMonster.h"
#include "game/TrigPoly.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x80143340
 * @note Size: 0x74
 *
 * dst = the rotation `axisAngle` describes: {axis * sin(angle / 2),
 * cos(angle / 2)}. Returns dst.
 * The paired-single tail is hand-written: as a PsVec inline, MWCC keeps
 * the sine and cosine in saved registers.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 * @note Match: 100%
 */
Quaternion *AxisAngleToQuat(register Quaternion *dst, register AxisAngle *axisAngle) {
    f32 sinHalf;
    f32 cosHalf;

    SinCosPoly(&sinHalf, &cosHalf, axisAngle->angle * kHalf);
#ifdef __MWERKS__ // clang-format off
    ASM {
        lfs     f0, sinHalf
        psq_l   f2, 8(axisAngle), 1, 0
        psq_l   f1, 0(axisAngle), 0, 0
        ps_mul  f2, f2, f0
        lfs     f3, cosHalf
        ps_mul  f1, f1, f0
        ps_merge00 f2, f2, f3
        psq_st  f1, 0(dst), 0, 0
        psq_st  f2, 8(dst), 0, 0
    }
#else // clang-format on
    dst->x = axisAngle->axis.x * sinHalf;
    dst->y = axisAngle->axis.y * sinHalf;
    dst->z = axisAngle->axis.z * sinHalf;
    dst->w = cosHalf;
#endif
    return dst;
}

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
 * The `twoPtr` alias of `two` and the `if (1)` block are artificial
 * register-allocator perturbations with no confirmed basis in retail source.
 * They only shift register allocation and are value-identical.
 * @note Match: 99.85% (fuzzy) 0 (objcmp) 2 (rawdiff)
 */
void QuatToMtx44(Mtx44 dst, Quaternion *quat) {
    f32 x = quat->x;
    f32 y = quat->y;
    f32 z = quat->z;
    f32 w = quat->w;
    f32 xx = x * x, yy = y * y, zz = z * z;
    f32 xy = x * y, zx = z * x, yz = y * z;
    f32 wx = w * x, wy = w * y, wz = w * z;
    f32 one = kFloatOne;
    f32 two = kMathTwo;
    f32 *twoPtr;
    f32 zero = g_zeroFloat;

    dst[0][0] = one - two * (yy + zz);
    dst[0][1] = two * (xy + wz);
    twoPtr = &two;
    if (1) {
        dst[0][2] = *twoPtr * (zx - wy);
        dst[1][0] = two * (xy - wz);
        dst[1][1] = one - two * (xx + zz);
    }
    dst[1][2] = two * (yz + wx);

    dst[2][0] = two * (zx + wy);
    dst[2][1] = two * (yz - wx);
    dst[2][2] = one - two * (xx + yy);

    dst[0][3] = dst[1][3] = dst[2][3] = zero;
    dst[3][0] = dst[3][1] = dst[3][2] = zero;
    dst[3][3] = one;
}
