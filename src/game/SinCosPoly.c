#include <dolphin/types.h>
#include "game/SinCosPoly.h"
#include "game/SinPoly.h"
#include "game/CosPoly.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* {PI/2, 2/PI} - CONFIRMED by reading the actual bytes at this address
 * straight out of the retail DOL (0x3fc90fdb/0x3f22f983 = 1.5707963705/
 * 0.6366197467 exactly), not guessed: the classic Cody-Waite-style
 * range-reduction pair (multiply by 2/PI and round to get a quadrant
 * count, multiply the rounded count by PI/2 and subtract to reduce the
 * angle into [-PI/4, PI/4]). Corrects an earlier wrong guess ("2*pi-ish
 * range unit") that was never checked against the real ROM bytes. */
extern const f32 g_sinCosRangeReduction;
/* CONFIRMED (same direct-DOL-read method as g_sinCosRangeReduction) to be
 * 2 interleaved minimax polynomials plus a quadrant sign table, laid out
 * as 18 f32s (indices 0-17, byte offset = index*4):
 *   idx 0,2,4,6,8  = sin(x)/x coefficients for x^10,x^8,x^6,x^4,x^2 (Horner
 *                    order): -2.39e-8, 2.7526e-6, -1.98409e-4, 8.33333e-3,
 *                    -0.166667 - matches sin(x)=x*(1+c8*x^2+c6*x^4+c4*x^6+
 *                    c2*x^8+c0*x^10) almost exactly against the textbook
 *                    Taylor terms (-1/6, 1/120, -1/5040, 1/362880,
 *                    -1/39916800), each nudged slightly off-Taylor - real
 *                    minimax coefficients, not truncated Taylor.
 *   idx 1,3,5,7,9  = cos(x) coefficients for x^10,x^8,x^6,x^4,x^2, same
 *                    Horner order: -2.605e-7, 2.47609e-5, -1.38884e-3,
 *                    4.16666e-2, -0.5 - matches cos(x)=1+c9*x^2+c7*x^4+
 *                    c5*x^6+c3*x^8+c1*x^10 against (-1/2, 1/24, -1/720,
 *                    1/40320, -1/3628800), same minimax-nudged pattern.
 *   idx 10,11      = {1.0, 1.0} - the "+1" constant term added into the
 *                    Horner chain (paired-single, one lane per output).
 *   idx 12-17      = quadrant-indexed (sinSign, cosSign) pairs, selected
 *                    by byte offset (quadrant+5)*8 i.e. float index
 *                    (quadrant+5)*2: quadrant 0->idx10,11 (this is why the
 *                    formula starts at +5, not +0 - it reuses the {1,1}
 *                    slot as quadrant 0's sign pair since both are
 *                    already positive there) = (+1,+1); quadrant
 *                    1->idx12,13=(+1,-1); quadrant 2->idx14,15=(-1,-1);
 *                    quadrant 3->idx16,17=(-1,+1).
 * Declared as a bare scalar (not its real 0x48-byte array size) so
 * MWCC's sda21-eligibility check (based on the DECLARED type's size in
 * this TU, not the real linked object) still picks single-instruction
 * @sda21 addressing - the established convention in this project for
 * any oversized sdata2 blob accessed via manual offsets. */
extern const f32 g_sinCosPolyTable;
/* Single-function counterparts of g_sinCosPolyTable: five cos(x) and five
 * sin(x)/x coefficients (x^10 down to x^2, the same values as
 * g_sinCosPolyTable's lanes) followed by 1.0. Declared in .sdata2 so the
 * asm's `la rN, sym(r0)` assembles to retail's `li rN, sym@sda21`; an
 * array this size isn't small data by default. */
__declspec(section ".sdata2") extern const f32 g_cosPolyCoeffs[6];
__declspec(section ".sdata2") extern const f32 g_sinPolyCoeffs[6];

/**
 * @note Address: 0x801408F4
 * @note Size: 0xBC
 * @note Match: 99.68% (fuzzy)
 *
 * A combined sin+cos computation: range-reduces `angle` into a small
 * interval via a quantized round-to-nearest trick (a paired-single
 * store/reload through a non-default GQR, `qr3`, configured elsewhere
 * to convert float<->fixed-point on the fly - the classic Gekko "round
 * without an explicit round instruction" idiom), determines a quadrant
 * (0-3) by combining the rounded count's parity/sign with the
 * original angle's sign bit (extracted by reinterpreting the float's
 * bits as an int and `srawi`), evaluates a shared minimax polynomial
 * in the reduced angle for both outputs at once (paired-single
 * throughout), and finally applies a quadrant-indexed sign/swap pair
 * (looked up at `g_sinCosPolyTable + (quadrant+5)*8`) to produce the final
 * signed sin and cos values - written to `*outA` (confirmed sin(angle)
 * - see game/AxisAngleToMtx44.c's own Rodrigues-formula call site,
 * whose shape pins down which output is which) and `*outB` (confirmed
 * cos(angle)). Real Gekko paired-single SIMD + a real conditional
 * branch, m2c can't decode any of it - hand-transcribed directly from
 * disasm (build/GKREB2/asm/auto_01_801405CC_text.s), not derived.
 * Called from game/BuildRotationMatrices.c and
 * game/sweep/sweep_80041998.c (both confirmed unregressed - still
 * byte-exact - after fixing their stale K&R `fn_801408F4(f32*, f32*,
 * f32)` declarations to the real name). raw_bytes_match: 5/49
 * mismatches, all confined to one isolated register-choice tie-break
 * (retail picks r6 for the `pRange` pointer at function entry, this
 * compile picks r5 - the exact same class of gap the decomp-permuter
 * has closed elsewhere in this project, see kero_permuter_setup
 * memory) - the entire polynomial/lookup body from the branch onward
 * is already byte-identical.
 */
void SinCosPoly(register f32 *outA, register f32 *outB, register f32 angle) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7;
    register const f32 *pRange = &g_sinCosRangeReduction;
    f32 slot;
    register const f32 *pSlot = &slot;
    register s32 gA, gB;

#ifdef __MWERKS__ // clang-format off
    ASM {
        fmr        ps_4, angle
        psq_l      ps_0, 0(pRange), 0, 0
        ps_abs     ps_2, ps_4
        ps_muls1   ps_3, ps_2, ps_0
        psq_st     ps_3, 0(pSlot), 1, 3
        psq_l      ps_3, 0(pSlot), 1, 3
        lha        gB, 0(pSlot)
        fnmsubs    ps_3, ps_3, ps_0, ps_2
        andi.      gA, gB, 1
        stfs       ps_4, 0(pSlot)
        beq        skip_reflect
        fsubs      ps_3, ps_0, ps_3
skip_reflect:
    }
#endif // clang-format on

    {
        register const f32 *pTable = &g_sinCosPolyTable;

#ifdef __MWERKS__ // clang-format off
        ASM {
            lwz        gA, 0(pSlot)
            psq_l      ps_2, 0(pTable), 0, 0
            srawi      gA, gA, 31
            fmuls      ps_0, ps_3, ps_3
            psq_l      ps_4, 0x20(pTable), 0, 0
            xor        gB, gB, gA
            psq_l      ps_7, 0x28(pTable), 0, 0
            andi.      gB, gB, 3
            fmuls      ps_1, ps_0, ps_0
            psq_l      ps_5, 0x10(pTable), 0, 0
            ps_madd    ps_4, ps_4, ps_0, ps_7
            psq_l      ps_6, 0x18(pTable), 0, 0
            ps_mul     ps_2, ps_2, ps_0
            ps_mul     ps_5, ps_5, ps_0
            ps_madd    ps_6, ps_6, ps_1, ps_4
            psq_l      ps_4, 0x8(pTable), 0, 0
            addi       gB, gB, 5
            ps_mul     ps_2, ps_2, ps_1
            ps_mul     ps_4, ps_4, ps_1
            ps_madd    ps_5, ps_5, ps_1, ps_6
            ps_merge00 ps_0, ps_3, ps_7
            slwi       gB, gB, 3
            psq_lx     ps_7, gB, pTable, 0, 0
            ps_madd    ps_4, ps_4, ps_1, ps_5
            ps_madd    ps_2, ps_2, ps_1, ps_4
            ps_mul     ps_2, ps_2, ps_0
            ps_mul     ps_1, ps_2, ps_7
            psq_st     ps_1, 0(outA), 1, 0
            ps_merge10 ps_1, ps_1, ps_1
            psq_st     ps_1, 0(outB), 1, 0
        }
#endif // clang-format on
    }
}

/**
 * @note Address: 0x801409B0
 * @note Size: 0x80
 * @note Match: 100.00% (fuzzy)
 *
 * cos(a): the same range reduction and quadrant handling as SinCosPoly,
 * with a single cos polynomial. Hand-written paired-single code, which
 * MWCC for GameCube has no C spelling for.
 */
asm f32 CosPoly(register f32 a) {
    // clang-format off
    nofralloc
    la         r3, g_sinCosRangeReduction(r0)
    ps_abs     f1, f1
    psq_l      f0, 0x0(r3), 0, 0
    stwu       r1, -0x10(r1)
    ps_muls1   f2, f1, f0
    psq_st     f2, 0x8(r1), 1, 3
    psq_l      f2, 0x8(r1), 1, 3
    lha        r0, 0x8(r1)
    fnmsubs    f2, f2, f0, f1
    andi.      r3, r0, 1
    beq        reduced
    fsubs      f2, f0, f2
reduced:
    add        r0, r0, r3
    la         r3, g_cosPolyCoeffs(r0)
    fmuls      f0, f2, f2
    psq_l      f4, 0x10(r3), 0, 0
    psq_l      f2, 0x0(r3), 0, 0
    andi.      r0, r0, 2
    psq_l      f3, 0x8(r3), 0, 0
    ps_merge01 f1, f0, f4
    ps_mul     f0, f0, f0
    ps_mul     f2, f2, f1
    ps_mul     f3, f3, f1
    ps_mul     f4, f4, f1
    ps_mul     f2, f2, f0
    ps_madd    f3, f3, f0, f4
    ps_madd    f2, f2, f0, f3
    ps_sum0    f1, f2, f2, f2
    beq        done
    ps_neg     f1, f1
done:
    addi       r1, r1, 0x10
    blr
    // clang-format on
}

/**
 * @note Address: 0x80140A30
 * @note Size: 0x98
 * @note Match: 100.00% (fuzzy)
 *
 * sin(a), the sin half of SinCosPoly; the result takes a's sign.
 */
asm f32 SinPoly(register f32 a) {
    // clang-format off
    nofralloc
    fmr        f3, f1
    la         r3, g_sinCosRangeReduction(r0)
    psq_l      f0, 0x0(r3), 0, 0
    stwu       r1, -0x10(r1)
    ps_abs     f1, f3
    ps_muls1   f2, f1, f0
    psq_st     f2, 0x8(r1), 1, 3
    psq_l      f2, 0x8(r1), 1, 3
    lha        r0, 0x8(r1)
    fnmsubs    f2, f2, f0, f1
    andi.      r3, r0, 1
    stfs       f3, 0x8(r1)
    beq        reduced
    fsubs      f2, f0, f2
reduced:
    fmuls      f0, f2, f2
    lwz        r3, 0x8(r1)
    srwi       r3, r3, 30
    ps_mul     f1, f0, f2
    andi.      r3, r3, 2
    ps_mul     f0, f0, f0
    xor        r0, r0, r3
    la         r3, g_sinPolyCoeffs(r0)
    ps_merge00 f1, f1, f2
    psq_l      f2, 0x0(r3), 0, 0
    psq_l      f3, 0x8(r3), 0, 0
    andi.      r0, r0, 2
    psq_l      f4, 0x10(r3), 0, 0
    ps_mul     f2, f2, f1
    ps_mul     f3, f3, f1
    ps_mul     f4, f4, f1
    ps_mul     f2, f2, f0
    ps_madd    f3, f3, f0, f4
    ps_madd    f2, f2, f0, f3
    ps_sum0    f1, f2, f2, f2
    beq        done
    ps_neg     f1, f1
done:
    addi       r1, r1, 0x10
    blr
    // clang-format on
}
