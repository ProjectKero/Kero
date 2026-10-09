#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/BlizzardMonster.h"
#include "game/TransformAndNormalizeVectors.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif


/**
 * @note Address: 0x801403E8
 * @note Size: 0xA4
 * @note Match: 100% (fuzzy)
 *
 * Same 4x4-matrix point transform as game/TransformPoints.c (mtx rows in
 * f0-f5, translation bias in f6/f7), but additionally re-normalizes each
 * transformed point afterward via the standard Gekko paired-single
 * fast-inverse-magnitude idiom (`ps_rsqrte` + one Newton-Raphson refine
 * step against the same `kRsqrtNRCoeffs` coefficient pair game/
 * Vec3NormalizeH.c uses - no threshold-skip branch here though, always
 * refines). Needs all 14 volatile float registers (f0-f13) live at once
 * for the matrix rows + per-point accumulators, forcing the loop-invariant
 * NR coefficient into nonvolatile f31 (hence the real stack
 * frame/stfd-f31 save here, absent from TransformPoints.c). Real Gekko
 * paired-single SIMD (m2c can't decode it), hand-transcribed directly
 * from disasm matching this project's existing asm-block idiom.
 *
 * Real caller confirmed: UpdateYawSpinMotion calls this with `count`=3
 * to re-normalize 3 in-place vectors after building a rotation matrix.
 * Real name/param types otherwise unconfirmed beyond the disasm-
 * confirmed (mtx, dst, src, count) shape.
 */
void TransformAndNormalizeVectors(register void *mtx, register void *dst, register void *src, register s32 count) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8, ps_9, ps_10, ps_11, ps_12, ps_13, ps_c;

#ifdef __MWERKS__ // clang-format off
    ASM {
        mtctr     count
        la        count, kRsqrtNRCoeffs(r0) /* count is dead after mtctr; its register takes the coefficients */
        psq_l     ps_c, 0(count), 0, 0
        psq_l     ps_0, 0(mtx), 0, 0
        psq_l     ps_1, 8(mtx), 0, 0
        psq_l     ps_2, 0x10(mtx), 0, 0
        psq_l     ps_3, 0x18(mtx), 0, 0
        psq_l     ps_4, 0x20(mtx), 0, 0
        psq_l     ps_5, 0x28(mtx), 0, 0
        psq_l     ps_6, 0x30(mtx), 0, 0
        psq_l     ps_7, 0x38(mtx), 0, 0
    loop:
        psq_l     ps_8, 0(src), 0, 0
        psq_l     ps_9, 8(src), 1, 0
        addi      src, src, 0xc
        ps_madds0 ps_10, ps_0, ps_8, ps_6
        ps_madds0 ps_11, ps_1, ps_8, ps_7
        ps_madds1 ps_10, ps_2, ps_8, ps_10
        ps_madds1 ps_11, ps_3, ps_8, ps_11
        ps_madds0 ps_12, ps_4, ps_9, ps_10
        ps_madds0 ps_13, ps_5, ps_9, ps_11
        ps_mul    ps_10, ps_12, ps_12
        ps_madd   ps_11, ps_13, ps_13, ps_10
        ps_sum0   ps_10, ps_11, ps_10, ps_10
        ps_rsqrte ps_8, ps_10
        fmuls     ps_9, ps_8, ps_10
        ps_muls1  ps_11, ps_8, ps_c
        fnmsubs   ps_9, ps_9, ps_8, ps_c
        fmuls     ps_8, ps_9, ps_11
        ps_muls0  ps_10, ps_12, ps_8
        ps_muls0  ps_11, ps_13, ps_8
        psq_st    ps_10, 0(dst), 0, 0
        psq_st    ps_11, 8(dst), 1, 0
        addi      dst, dst, 0xc
        bdnz      loop
    }
#endif // clang-format on
}
