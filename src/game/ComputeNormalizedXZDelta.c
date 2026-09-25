#include <dolphin/types.h>
#include "game/SharedConstants.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kRsqrtNRCoeffs;
extern f32 lbl_8029C898; /* a real .sbss global, always 0.0f at runtime since nothing decompiled writes it - see game/Vec3NormalizeH.c's own identical use */
extern const f32 kNormalizeEpsilon;
extern const f32 kDeltaVectorYZero; /* 0.0f, forced into the delta vector's Y component - see this function's own comment */

/**
 * @note Address: 0x80140CB4
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * A fused "compute an XZ-plane delta vector, then normalize it in
 * place" helper: `dst = normalize({b.x - a.x, 0, b.z - a.z})`, forcing
 * the Y component to exactly 0 (a ground-plane/horizontal direction
 * vector between two 3D points) before running the same homogeneous
 * fast-inverse-sqrt normalize routine as game/Vec3NormalizeH.c (same
 * `kRsqrtNRCoeffs` coefficients, `lbl_8029C898` skip-if-already-
 * normalized gate, `kNormalizeEpsilon` near-zero floor,
 * `kFloatOne`-numerator division). Real Gekko paired-single SIMD,
 * hand-transcribed directly from disasm.
 */
void ComputeNormalizedXZDelta(register f32 *dst, register void *a, register void *b) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5;
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;
    register const f32 *pZero = &kDeltaVectorYZero;
    register f32 *pThresh1 = &lbl_8029C898;

#ifdef __MWERKS__ // clang-format off
    ASM {
        lfs       ps_2, 0(b)
        lfs       ps_1, 0(a)
        lfs       ps_0, 0(pZero)
        fsubs     ps_1, ps_2, ps_1
        psq_l     ps_3, 0(pNRCoef), 0, 0
        stfs      ps_1, 0(dst)
        lfs       ps_2, 8(b)
        lfs       ps_1, 8(a)
        fsubs     ps_1, ps_2, ps_1
        stfs      ps_1, 8(dst)
        stfs      ps_0, 4(dst)
        psq_l     ps_1, 0(dst), 0, 0
        psq_l     ps_0, 8(dst), 1, 0
        ps_mul    ps_1, ps_1, ps_1
        ps_madd   ps_0, ps_0, ps_0, ps_1
        ps_sum0.  ps_1, ps_0, ps_1, ps_1
        lfs       ps_0, 0(pThresh1)
        ps_cmpo0  cr0, ps_0, ps_1
        beq       skip_rsqrt
        ps_rsqrte ps_0, ps_1
        fmuls     ps_4, ps_0, ps_1
        ps_nmsub  ps_4, ps_4, ps_0, ps_3
        ps_muls1  ps_0, ps_0, ps_3
        fmuls     ps_0, ps_0, ps_4
        fmuls     ps_1, ps_1, ps_0
skip_rsqrt:
    }
#endif // clang-format on

    {
        register const f32 *pThresh2 = &kNormalizeEpsilon;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_0, 0(pThresh2)
            fcmpo    cr0, ps_1, ps_0
            cror     2, 1, 2
            bnelr
        }
#endif // clang-format on
    }

    {
        register const f32 *pOne = &kFloatOne;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs       ps_0, 0(pOne)
            psq_l     ps_2, 0(dst), 0, 0
            fdivs     ps_5, ps_0, ps_1
            psq_l     ps_0, 8(dst), 1, 0
            ps_muls0  ps_2, ps_2, ps_5
            ps_muls0  ps_0, ps_0, ps_5
            psq_st    ps_2, 0(dst), 0, 0
            psq_st    ps_0, 8(dst), 1, 0
        }
#endif // clang-format on
    }
}
