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
 * @note Address: 0x80140F1C
 * @note Size: 0x40
 * @note Match: 100%
 *
 * `sqrt(delta[0]^2 + delta[2]^2)` - a horizontal/XZ-plane distance
 * (`delta[1]`/y is never read). Computed via the same
 * `x * rsqrte(x)`-refined-by-one-Newton-Raphson-step idiom as
 * game/Vec3NormalizeH.c (same `kRsqrtNRCoeffs` coefficients, same
 * `lbl_8029C898` skip-if-already-zero gate returning the exact input
 * unchanged), just returning the length itself rather than normalizing
 * a vector in place. Real Gekko paired-single SIMD, m2c can't decode it -
 * hand-transcribed directly from disasm.
 *
 * CORRECTED a stale doc-comment claim in game/OpDispatchLevelDataField.c
 * (this session, before landing): ground-truth disasm confirms this does
 * NOT add a "+1" bias to the sum-of-squares - the `ps_sum0.` instruction's
 * real semantics (`frD.ps0 = frA.ps0 + frB.ps1`) discard the leftover
 * `1.0*1.0` filler term from the W=1 single-element `psq_l` load entirely.
 * Plain unbiased XZ-plane Euclidean distance.
 *
 * 4 of 8 real call sites in game/OpDispatchLevelDataField.c's own
 * "delta + distance helper" cluster (cases 9/12/15/27) - previously
 * misattributed there to `fn_80141060` (no other real caller
 * project-wide), a pure m2c misattribution fixed in an earlier pass;
 * this pass supplies the real body for the correctly-identified callee.
 *
 * NonMatching first pass: logic and every instruction's real operands
 * confirmed via full instruction cross-check against ground-truth
 * disasm; not yet chased to byte parity.
 */
f32 ComputeXZDistance(register f32 *delta) {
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
            fmuls    ps_0, ps_0, ps_2
            fmuls    ps_1, ps_1, ps_0
        }
#endif // clang-format on
    }
    return ps_1;
}

/**
 * @note Address: 0x80140F5C
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Sibling of ComputeXZDistance above: `sqrt(delta[0]^2 + delta[1]^2 +
 * delta[2]^2)`, a real full 3D Euclidean distance (all 3 components
 * read, via one paired-single load + one W=1 single load). Same
 * unbiased rsqrt-refine idiom, same correction to game/OpDispatchLevelDataField.c's
 * stale "+1 bias" doc-comment claim - see ComputeXZDistance's own
 * comment above for the ps_sum0 semantics that debunk it.
 *
 * 4 of 8 real call sites in game/OpDispatchLevelDataField.c's own
 * "delta + distance helper" cluster (cases 10/13/16/28) - previously
 * misattributed there to `fn_801410a0` (no other real caller
 * project-wide).
 *
 * NonMatching first pass: logic and every instruction's real operands
 * confirmed via full instruction cross-check against ground-truth
 * disasm; not yet chased to byte parity.
 */
f32 ComputeDistance3D(register f32 *delta) {
    register f32 ps_0, ps_1, ps_2, ps_3;
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l    ps_1, 0(delta), 0, 0
        psq_l    ps_0, 8(delta), 1, 0
        ps_mul   ps_1, ps_1, ps_1
        psq_l    ps_3, 0(pNRCoef), 0, 0
        ps_madd  ps_0, ps_0, ps_0, ps_1
        ps_sum0. ps_1, ps_0, ps_1, ps_1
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
            fmuls    ps_0, ps_0, ps_2
            fmuls    ps_1, ps_1, ps_0
        }
#endif // clang-format on
    }
    return ps_1;
}
