#include <dolphin/types.h>
#include "game/ComputeDistanceHelpers.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kRsqrtNRCoeffs; /* real {3.0f, 0.5f} pair, see game/Vec3NormalizeH.c */
extern f32 lbl_8029C898; /* a real .sbss global, always 0.0f at runtime - see game/Vec3NormalizeH.c */

/**
 * @note Address: 0x80140EE0
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * `1 / sqrt(delta[0]^2 + delta[2]^2)` - the reciprocal of the
 * horizontal/XZ-plane distance (`delta[1]`/y is never read). Real
 * Gekko paired-single SIMD, hand-transcribed directly from disasm.
 */
f32 ComputeXZInverseDistance(register f32 *delta) {
    register f32 ps_0, ps_1, ps_2, ps_3;
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;

#ifdef __MWERKS__ // clang-format off
    ASM {
        lfs      ps_1, 0(delta)
        psq_l    ps_3, 0(pNRCoef), 0, 0
        lfs      ps_0, 8(delta)
        fmuls    ps_1, ps_1, ps_1
        fmadds   ps_1, ps_0, ps_0, ps_1
    }
#endif // clang-format on
    {
        register f32 *pZero = &lbl_8029C898;
#ifdef __MWERKS__ // clang-format off
        ASM {
            lfs      ps_0, 0(pZero)
            ps_cmpo0 cr0, ps_0, ps_1
            beqlr
            ps_rsqrte ps_0, ps_1
            fmuls    ps_2, ps_0, ps_1
            ps_nmsub ps_2, ps_2, ps_0, ps_3
            ps_muls1 ps_0, ps_0, ps_3
            fmuls    ps_1, ps_0, ps_2
        }
#endif // clang-format on
    }
    return ps_1;
}
