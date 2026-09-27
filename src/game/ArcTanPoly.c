#include <dolphin/types.h>
#include "game/ArcTanPoly.h"

extern const f32 kFloatOne; /* .sdata float, 1.0f - same shared constant kHalfPi/kFloatPi sit next to */
extern const f32 kHalfPi;   /* .sdata float, PI/2 */
__declspec(section ".sdata2")
const f32 g_arcTanPolyCoeffs[8] = { /* minimax polynomial coefficients for atan(r), r in [0,1]:
                                 * an 8-lane Estrin-scheme table (2 paired-single lanes x 4 pairs),
                                 * same evaluation shape as game/ArcSinPoly.c's own
                                 * g_arcSinPolyCoeffs but without the extra folded-in kHalfPi/1.0f
                                 * copies (this function adds `+ r` and the `pi/2 -` reciprocal
                                 * correction as separate real instructions instead). */
    0.0028662257827818394f, -0.016165737062692642f, 0.042909614741802216f, -0.07528963685035706f,
    0.10656263679265976f, -0.14208899438381195f, 0.19993551075458527f, -0.33333146572113037f
};

/**
 * @note Address: 0x80140790
 * @note Size: 0xAC
 * @note Match: 100.00% (fuzzy)
 *
 * A real, standalone `f32 -> f32` arctangent minimax-polynomial
 * approximation, the same family as game/ArcSinPoly.c's `ArcSinPoly`:
 * if `|x| > 1.0`, reduces the domain via the identity
 * `atan(x) = pi/2 - atan(1/x)` (evaluating the polynomial on `1/|x|`
 * instead and subtracting from `pi/2` at the end); otherwise evaluates
 * directly on `|x|`. The polynomial itself is `r + r^3 * Q(r^2)` where
 * `Q` is a degree-6 polynomial in `r^2` (`g_arcTanPolyCoeffs`,
 * Estrin's method across 2 paired-single lanes). The final sign flip
 * reads `x`'s own sign bit via the same float-bits-through-stack
 * reinterpret trick as ArcSinPoly/SinCosPoly.
 *
 * Second parameter is real but never read by this function's own body
 * (confirmed via disasm - only `f1` is ever touched) - both real call
 * sites (game/Atan2Poly.c's own `Atan2Poly`, game/
 * SetupActorFogCurveParams.c) pass it anyway, matching this project's
 * established "real but locally-dead" argument pattern (see game/
 * ResetLevelExitGlobals.c's own `fn_80042794` doc comment for the
 * same idiom).
 *
 * Hand-transcribed as a full raw `asm` function, same technique and
 * same reason as ArcSinPoly/CosPoly/SinPoly: `kFloatOne`/`kHalfPi`
 * are read via real zero-register `@sda21` addressing the embedded-
 * `ASM{}`-block form can't reach, and the sign-bit reinterpret needs a
 * real GPR/FPR mix no portable-C rewrite reproduces exactly. First-
 * time decompile; honest first cut, not yet compiled/diffed against
 * retail.
 */
asm f32 ArcTanPoly(register f32 x, register f32 unused) {
    // clang-format off
    nofralloc
    fmr        f3, f1
    stwu       r1, -0x10(r1)
    lfs        f1, kFloatOne(r0)
    ps_abs     f2, f3
    stfs       f3, 8(r1)
    lwz        r0, 8(r1)
    ps_mr      f3, f2
    ps_cmpu0   cr0, f2, f1
    srwi       r0, r0, 31
    ble        reduced
    ps_div     f3, f1, f2
    ori        r0, r0, 2
reduced:
    fmuls      f0, f3, f3
    la         r3, g_arcTanPolyCoeffs(r0)
    psq_l      f4, 0x0(r3), 0, 0
    psq_l      f5, 0x8(r3), 0, 0
    ps_mul     f1, f0, f3
    psq_l      f6, 0x10(r3), 0, 0
    psq_l      f7, 0x18(r3), 0, 0
    andi.      r3, r0, 2
    ps_mul     f2, f1, f0
    ps_mul     f0, f0, f0
    ps_merge00 f1, f2, f1
    ps_mul     f4, f4, f1
    ps_mul     f5, f5, f1
    ps_mul     f6, f6, f1
    ps_mul     f7, f7, f1
    ps_mul     f4, f4, f0
    ps_mul     f5, f5, f0
    ps_madd    f6, f6, f0, f7
    ps_mul     f4, f4, f0
    ps_madd    f5, f5, f0, f6
    ps_madd    f4, f4, f0, f5
    ps_sum0    f1, f4, f4, f4
    fadds      f1, f1, f3
    beq        no_recip_fixup
    lfs        f2, kHalfPi(r0)
    fsubs      f1, f2, f1
no_recip_fixup:
    andi.      r3, r0, 1
    beq        done
    ps_neg     f1, f1
done:
    addi       r1, r1, 0x10
    blr
    // clang-format on
}
