#include "game/ScaleMtx44Rows3.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x80140174
 * @note Size: 0x6C
 * @note Match: 100%
 *
 * Scales every one of a Mtx44's own 4 rows, all 4 columns, element-wise by a
 * shared per-axis vector (col0 *= v.x, col1 *= v.y, col2 *= v.z, col3 *=
 * v[3]) - confirmed via retail disasm (a real Gekko paired-single ps_mul
 * sequence applied identically to all 4 rows, no branches). Was previously
 * unclaimed, address-contiguous right after ScaleMtx44Rows3 above; called by
 * BuildNodeWorldToLocalMtx (with an inverse-scale vector, to undo a Actor's
 * own per-axis scale when building its world-to-local transform) and game/
 * UpdateBottleCapGallery. Hand-transcribed as a real asm island, same
 * convention as ScaleMtx44Rows3 above.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 */
void ScaleMtx44ByAxisVec(register void *outMtx, register void *scale) {
    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l   f0, 0(scale), 0, 0
        psq_l   f2, 0(outMtx), 0, 0
        psq_l   f1, 8(scale), 1, 0
        psq_l   f3, 8(outMtx), 0, 0
        ps_mul  f2, f2, f0
        ps_mul  f3, f3, f1
        psq_st  f2, 0(outMtx), 0, 0
        psq_st  f3, 8(outMtx), 0, 0
        psq_l   f2, 0x10(outMtx), 0, 0
        psq_l   f3, 0x18(outMtx), 0, 0
        ps_mul  f2, f2, f0
        ps_mul  f3, f3, f1
        psq_st  f2, 0x10(outMtx), 0, 0
        psq_st  f3, 0x18(outMtx), 0, 0
        psq_l   f2, 0x20(outMtx), 0, 0
        psq_l   f3, 0x28(outMtx), 0, 0
        ps_mul  f2, f2, f0
        ps_mul  f3, f3, f1
        psq_st  f2, 0x20(outMtx), 0, 0
        psq_st  f3, 0x28(outMtx), 0, 0
        psq_l   f2, 0x30(outMtx), 0, 0
        psq_l   f3, 0x38(outMtx), 0, 0
        ps_mul  f2, f2, f0
        ps_mul  f3, f3, f1
        psq_st  f2, 0x30(outMtx), 0, 0
        psq_st  f3, 0x38(outMtx), 0, 0
    }
#endif // clang-format on
}

/**
 * @note Address: 0x80140120
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Scales a Mtx44's own first 3 rows in place by a per-axis scale vector (row0
 * *= scale.x, row1 *= scale.y, row2 *= scale.z, row3 untouched) - confirmed
 * via retail disasm (a real Gekko paired-single ps_muls0/ps_muls1 sequence,
 * no branches). Hand-transcribed as a real asm island (matching this
 * project's own ps_math_asm_blocks convention) rather than plain scalar C,
 * since MWCC's own auto-vectorizer did not reproduce retail's exact
 * paired-single form from a straightforward scalar rewrite (0xC4 vs retail's
 * 0x54 bytes). Was previously unclaimed; called by BuildNodeWorldToLocalMtx's
 * own 3 functions whenever a Actor's own ACTOR_FLAG_SCALED bit is set.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 */
void ScaleMtx44Rows3(register void *outMtx, register void *scale) {
    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l   f0, 0(scale), 0, 0
        psq_l   f2, 0(outMtx), 0, 0
        psq_l   f3, 8(outMtx), 0, 0
        ps_muls0 f2, f2, f0
        psq_l   f1, 8(scale), 1, 0
        ps_muls0 f3, f3, f0
        psq_st  f2, 0(outMtx), 0, 0
        psq_st  f3, 8(outMtx), 0, 0
        psq_l   f2, 0x10(outMtx), 0, 0
        psq_l   f3, 0x18(outMtx), 0, 0
        ps_muls1 f2, f2, f0
        ps_muls1 f3, f3, f0
        psq_st  f2, 0x10(outMtx), 0, 0
        psq_st  f3, 0x18(outMtx), 0, 0
        psq_l   f2, 0x20(outMtx), 0, 0
        psq_l   f3, 0x28(outMtx), 0, 0
        ps_muls0 f2, f2, f1
        ps_muls0 f3, f3, f1
        psq_st  f2, 0x20(outMtx), 0, 0
        psq_st  f3, 0x28(outMtx), 0, 0
    }
#endif // clang-format on
}
