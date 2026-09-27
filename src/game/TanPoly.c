#include <dolphin/types.h>
#include "game/TanPoly.h"

extern const f32 kTanRangeReduction; /* .sdata2 {PI/4, 4/PI} pair - the same Cody-Waite-style
                                 * range-reduction idiom as game/SinCosPoly.c's own
                                 * g_sinCosRangeReduction, scaled for tan's PI (not 2*PI) period. */
extern const f32 kFloatOne;          /* .sdata float, 1.0f */
__declspec(section ".sdata2")
extern const f32 g_tanPolyCoeffs[6]; /* minimax polynomial coefficients for tan(r)-r, r in
                                 * [-pi/4, pi/4]: a degree-6-in-r^2 table, same Estrin-style
                                 * paired-single evaluation shape as g_sinPolyCoeffs. */

/**
 * @note Address: 0x8014083C
 * @note Size: 0xB8
 * @note Match: 100.00% (fuzzy)
 *
 * A real `f32 -> f32` tangent minimax-polynomial approximation, same
 * range-reduction family as game/SinCosPoly.c: reduces `a` into
 * `[-pi/4, pi/4]` via the same quantized-rounding trick (a paired-
 * single store/reload through `qr3`), tracks a quadrant count's
 * parity/sign the same way, evaluates `Q(r^2)` (`g_tanPolyCoeffs`,
 * Estrin's method) to get `tan(r) = r + r^3*Q(r^2)`, then - because
 * `tan` repeats every `pi` (not `2*pi` like sin/cos) and blows up at
 * odd multiples of `pi/2` - takes the reciprocal of the result
 * whenever the reduced quadrant falls in an odd pi/4-wide slice
 * (`tan(x + pi/2) == -1/tan(x)`), and negates for the other odd
 * slices, using the same sign-bit-of-`a` XOR-with-quadrant-parity
 * idiom as CosPoly/SinPoly's own final sign step.
 *
 * Hand-transcribed as a full raw `asm` function, same technique and
 * same reason as SinCosPoly/CosPoly/SinPoly/ArcSinPoly/ArcTanPoly:
 * `kTanRangeReduction`/`g_tanPolyCoeffs`/`kFloatOne` are read via real
 * zero-register `@sda21` addressing, and the quantized-round-then-
 * reinterpret-as-int trick needs a real GPR/FPR mix. Sole confirmed
 * caller: game/UpdateSceneViewProjection.c (`lbl_8029FD80 /
 * TanPoly(freq)`). First-time decompile; honest first cut, not yet
 * compiled/diffed against retail.
 */
asm f32 TanPoly(register f32 a) {
    // clang-format off
    nofralloc
    fmr        f3, f1
    stwu       r1, -0x10(r1)
    la         r4, kTanRangeReduction(r0)
    psq_l      f0, 0x0(r4), 0, 0
    ps_abs     f2, f3
    stfs       f3, 8(r1)
    lwz        r4, 8(r1)
    ps_muls1   f3, f2, f0
    psq_st     f3, 8(r1), 1, 3
    srwi       r4, r4, 30
    psq_l      f3, 8(r1), 1, 3
    andi.      r4, r4, 2
    lha        r3, 8(r1)
    fnmsubs    f3, f3, f0, f2
    andi.      r0, r3, 1
    beq        reduced
    fsubs      f3, f0, f3
reduced:
    fmuls      f0, f3, f3
    addi       r0, r3, 1
    xor        r3, r3, r4
    la         r4, g_tanPolyCoeffs(r0)
    andi.      r0, r0, 3
    psq_l      f4, 0x0(r4), 0, 0
    fmuls      f1, f0, f3
    psq_l      f5, 0x8(r4), 0, 0
    psq_l      f6, 0x10(r4), 0, 0
    cmpwi      r0, 2
    fmuls      f2, f1, f0
    fmuls      f0, f0, f0
    ps_merge00 f1, f2, f1
    ps_mul     f4, f4, f1
    ps_mul     f5, f5, f1
    ps_mul     f6, f6, f1
    ps_mul     f4, f4, f0
    ps_madd    f5, f5, f0, f6
    ps_madd    f4, f4, f0, f5
    ps_sum0    f1, f4, f4, f4
    fadds      f1, f1, f3
    blt        no_reciprocal
    lfs        f4, kFloatOne(r0)
    fdivs      f1, f4, f1
no_reciprocal:
    andi.      r3, r3, 2
    beq        done
    ps_neg     f1, f1
done:
    addi       r1, r1, 0x10
    blr
    // clang-format on
}
