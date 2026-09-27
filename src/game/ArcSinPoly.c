#include <dolphin/types.h>

extern const f32 kHalfPi; /* .sdata float constant, real value PI/2 - same shared constant
                           * game/GetReflectionAngle.c's own GetReflectionAngle uses. */
extern const f32 lbl_802A003C; /* .sdata2 float, real value 1.0f - domain-edge |x|>=1 threshold */
extern const f32 lbl_802A0040; /* .sdata2 float, real value 0.0f - sign-of-x compare at the domain edge */
__declspec(section ".sdata2") extern const f32 g_arcSinPolyCoeffs[9]; /* the minimax
                                 * polynomial coefficient table for the non-edge path: indices
                                 * 0-6 are c0..c6 (Estrin-scheme, 2-lane paired-single chain),
                                 * index 7 is a 2nd copy of kHalfPi (folded into the "odd" lane's
                                 * own constant term), index 8 is a 2nd copy of 1.0f. */
extern const f32 kRsqrtNRCoeffs; /* .sdata {3.0f, 0.5f} pair - same shared Newton-Raphson rsqrt
                                  * refinement coefficients as game/Vec3NormalizeH.c/
                                  * game/ComputeNormalizedXZDelta.c/game/ComputeNormalizedDelta.c. */

/**
 * @note Address: 0x801405CC
 * @note Size: 0xC4
 * @note Match: 100.00% (fuzzy)
 *
 * A real, standalone `f32 -> f32` arcsine minimax-polynomial
 * approximation (confirmed via direct disasm, not the "atan2-shaped"
 * hypothesis this port's own game/GetReflectionAngle.c doc comment used
 * to flag as unconfirmed): `fmr f9, f1` captures a genuine single float
 * argument at entry (no hidden 2nd operand - the ATAN2-style implicit
 * convention some callers rely on for game/GetReflectionAngle.c's own
 * `GetReflectionAngle` is a property of THAT thin wrapper reusing this
 * function's own single-argument f1 slot, not evidence this function
 * itself takes 2 arguments).
 *
 * If `|x| >= 1.0`, clamps to the domain edge: returns `-kHalfPi` if
 * `x < 0`, else `+kHalfPi` (both real .sdata copies of PI/2, avoiding a
 * NaN from the polynomial's own `sqrt(1-|x|)` term going negative).
 * Otherwise evaluates `asin(x) = sign(x) * (kHalfPi - sqrt(1-|x|) *
 * Q(|x|))` where `Q` is a degree-6 polynomial in `|x|` (coefficients
 * `g_arcSinPolyCoeffs[0..6]`, `kHalfPi` folded in as `Q`'s own constant term)
 * evaluated via Estrin's method across 2 paired-single lanes at once,
 * and `1/sqrt(1-|x|)` via the same `ps_rsqrte` + one Newton-Raphson step
 * idiom (`kRsqrtNRCoeffs`) as the normalize helpers - real Gekko
 * paired-single SIMD, m2c cannot decode any of it (see
 * kero_ps_math_asm_blocks memory). The final sign flip reads `x`'s own
 * sign bit via the classic float-bits-through-stack reinterpret trick
 * (`stfs`/`lwz`/`cmpwi`), same idiom as game/SinCosPoly.c's own
 * quadrant-sign extraction.
 *
 * Hand-transcribed as a full raw `asm` function (not the usual embedded
 * `ASM { ... }`-block-inside-a-C-function idiom this project otherwise
 * prefers) - the single-use `lbl_802A0040`/`kHalfPi` sda21 constants are
 * each read directly via retail's own real `lfs fN, symbol(r0)` zero-
 * register addressing (same technique as dolphin/mtx/mtx44.c's own
 * `BuildOrthoMtx44`), which the embedded-`ASM{}`-block form cannot reach: an
 * external symbol's `@sda21` relocation is only ever accepted by this
 * compiler as part of ordinary C-level codegen (a `register f32 *`
 * initializer), never as literal text inside an `ASM{}` block (confirmed
 * by game/TransformAndNormalizeVectors.c's own exhaustive attempt) - and
 * a synthesized pointer-variable register for a single-use constant
 * doesn't fold away the way it does for a multi-use table base, leaving
 * a real extra address-materialization instruction retail's own bytes
 * don't have. This function's own domain-edge constants are read exactly
 * once each with no other live pointer competing for a register, so
 * direct zero-register addressing reproduces retail exactly with no
 * register-allocation guesswork.
 *
 * Called from game/GetReflectionAngle.c's own `GetReflectionAngle`, which is
 * exactly `kHalfPi - ArcSinPoly(x) == kHalfPi - asin(x) == acos(x)` -
 * see that file's own updated doc comment. This coefficient table
 * (`g_arcSinPolyCoeffs`) does not match any known value set in the
 * tww/ac-decomp/pikmin2/smstrikers reference decomps' own math libraries
 * (grepped directly, no hit) - a genuinely project-local (or at least
 * not-yet-cross-referenced) minimax fit, not ported from a shared SDK
 * source.
 */
asm f32 ArcSinPoly(register f32 x) {
    // clang-format off
    nofralloc
    fmr        f9, f1
    lfs        f0, lbl_802A003C(r0)
    stwu       r1, -0x10(r1)
    ps_abs     f2, f9
    fcmpo      cr0, f2, f0
    cror       2, 1, 2
    bne        poly_path
    lfs        f0, lbl_802A0040(r0)
    fcmpo      cr0, f9, f0
    bge        positive_domain
    lfs        f0, kHalfPi(r0)
    fneg       f1, f0
    b          done
positive_domain:
    lfs        f1, kHalfPi(r0)
    b          done
poly_path:
    la         r3, g_arcSinPolyCoeffs(r0)
    fmuls      f3, f2, f2
    psq_l      f4, 0x20(r3), 1, 0
    psq_l      f6, 0(r3), 0, 0
    ps_merge00 f1, f2, f4
    psq_l      f7, 8(r3), 0, 0
    fsubs      f4, f4, f2
    psq_l      f8, 0x10(r3), 0, 0
    psq_l      f0, 0x18(r3), 0, 0
    ps_mul     f6, f6, f3
    ps_rsqrte  f5, f4
    la         r3, kRsqrtNRCoeffs(r0)
    ps_mul     f7, f7, f3
    psq_l      f2, 0(r3), 0, 0
    ps_madd    f8, f8, f3, f0
    stfs       f9, 8(r1)
    fmuls      f0, f5, f4
    lwz        r3, 8(r1)
    ps_mul     f6, f6, f3
    ps_madd    f7, f7, f3, f8
    cmpwi      r3, 0
    ps_muls1   f9, f5, f2
    fnmsubs    f0, f0, f5, f2
    ps_madd    f6, f6, f3, f7
    fmuls      f5, f9, f0
    lfs        f0, kHalfPi(r0)
    ps_mul     f6, f6, f1
    fmuls      f4, f4, f5
    ps_sum0    f1, f6, f6, f6
    fnmsubs    f1, f4, f1, f0
    bge        done
    ps_neg     f1, f1
done:
    addi       r1, r1, 0x10
    blr
    // clang-format on
}
