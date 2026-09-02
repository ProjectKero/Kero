#include <dolphin/types.h>
#include "game/SinCosPoly.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* {2*pi-ish range unit, 1/(range unit)} - range-reduction pair, real
 * values not independently confirmed. */
extern f32 lbl_8029FF58;
/* Minimax polynomial coefficients (indices 0-3, paired) plus a
 * quadrant-indexed sign/swap table (indices 5-8, paired, selected by
 * `(quadrant + 5) * 8`) - real values not independently confirmed.
 * Declared as a bare scalar (not its real 0x48-byte array size) so
 * MWCC's sda21-eligibility check (based on the DECLARED type's size in
 * this TU, not the real linked object) still picks single-instruction
 * @sda21 addressing - the established convention in this project for
 * any oversized sdata2 blob accessed via manual offsets. */
extern f32 lbl_8029FF98;

/**
 * @note Address: 0x801408F4
 * @note Size: 0xBC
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
 * (looked up at `lbl_8029FF98 + (quadrant+5)*8`) to produce the final
 * signed sin and cos values - written to `*outA` (confirmed sin(angle)
 * - see game/AxisAngleToMtx44.c's own Rodrigues-formula call site,
 * whose shape pins down which output is which) and `*outB` (confirmed
 * cos(angle)). Real Gekko paired-single SIMD + a real conditional
 * branch, m2c can't decode any of it - hand-transcribed directly from
 * disasm (build/GKREB2/asm/auto_01_801405CC_text.s), not derived.
 * Called from game/sweep/sweep_80141FA0.c and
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
    register f32 *pRange = &lbl_8029FF58;
    f32 slot;
    register f32 *pSlot = &slot;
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
        register f32 *pTable = &lbl_8029FF98;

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
