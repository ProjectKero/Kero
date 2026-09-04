#include <dolphin/types.h>

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kRsqrtNRCoeffs;

/**
 * @note Address: 0x801403E8
 * @note Size: 0xA4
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
 * No confirmed callers yet (address falls between game/TransformPoints.c
 * and game/RotateVectors.c, part of the same small matrix-transform
 * utility cluster at 0x8014038C-0x80140570). Real name/param types
 * unconfirmed beyond the disasm-confirmed (mtx, dst, src, count) shape.
 *
 * NonMatching, 3/42 raw diffs: retail reuses `count`'s own GPR (r6, dead
 * after the `mtctr` consumes it) to hold `pNRCoef`'s address, materialized
 * right after `mtctr`; this compile allocates a fresh register (r7)
 * instead, materialized one instruction earlier. Tried reordering the
 * `pNRCoef`/`ps_*` register-variable declarations and folding `count`
 * itself into `pNRCoef` via a same-size cast (both regressed or had no
 * effect) - MWCC's decompiler-permuter can't be used here (its C parser
 * doesn't understand this project's inline-asm `ASM { ... }` block
 * syntax, hard errors on it). RE-TRIED 2026-09-04: moving the address
 * materialization itself into the `ASM` block as an explicit
 * instruction right after `mtctr` (`li pNRCoef, kRsqrtNRCoeffs@sda21` and
 * also `addi pNRCoef, r13, kRsqrtNRCoeffs@sda21`) - both are flatly
 * rejected by MWCC's inline assembler ("illegal object reference in
 * constant expression"); unlike memory-operand positions (`0(pNRCoef)`),
 * an external symbol's `@sda21` relocation is only ever accepted by
 * this compiler as part of ordinary C-level codegen (a `register f32 *`
 * initializer, as used here), never as literal text inside an `ASM{}`
 * block - confirmed no working syntax exists anywhere else in this
 * project either (project-wide grep for `@sda21` inside an asm block
 * found zero examples). Logic/values fully correct otherwise (confirmed
 * via full instruction diff). Not chased further.
 */
void TransformAndNormalizeVectors(register void *mtx, register void *dst, register void *src, register s32 count) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8, ps_9, ps_10, ps_11, ps_12, ps_13, ps_c;
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;

#ifdef __MWERKS__ // clang-format off
    ASM {
        mtctr     count
        psq_l     ps_c, 0(pNRCoef), 0, 0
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
