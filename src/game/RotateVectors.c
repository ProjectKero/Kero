#include <dolphin/types.h>
#include "game/RotateVectors.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x8014048C
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Same shape as game/TransformPoints.c's per-point paired-single
 * multiply-accumulate loop, but only reads the first 3 matrix row-pairs
 * (f0-f5, 0x30 bytes) and never adds a translation bias - i.e. rotates
 * `count` packed vec3 direction vectors from `src` into `dst` by the 3x3
 * part of `mtx` only, ignoring any translation row. Real Gekko
 * paired-single SIMD (m2c can't decode it), hand-transcribed directly
 * from disasm matching this project's existing asm-block idiom.
 *
 * No confirmed callers yet. Part of the same small matrix-transform
 * utility cluster at 0x8014038C-0x80140570 as game/TransformPoints.c/
 * game/TransformAndNormalizeVectors.c/game/TransformPoint.c/
 * game/RotatePoint.c. Real name/param types unconfirmed beyond the
 * disasm-confirmed (mtx, dst, src, count) shape.
 */
void RotateVectors(register void *mtx, register void *dst, register void *src, register s32 count) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8, ps_9;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l     ps_0, 0(mtx), 0, 0
        psq_l     ps_1, 8(mtx), 0, 0
        psq_l     ps_2, 0x10(mtx), 0, 0
        psq_l     ps_3, 0x18(mtx), 0, 0
        psq_l     ps_4, 0x20(mtx), 0, 0
        psq_l     ps_5, 0x28(mtx), 0, 0
        mtctr     count
    loop:
        psq_l     ps_6, 0(src), 0, 0
        psq_l     ps_7, 8(src), 1, 0
        addi      src, src, 0xc
        ps_muls0  ps_8, ps_0, ps_6
        ps_muls0  ps_9, ps_1, ps_6
        ps_madds1 ps_8, ps_2, ps_6, ps_8
        ps_madds1 ps_9, ps_3, ps_6, ps_9
        ps_madds0 ps_8, ps_4, ps_7, ps_8
        ps_madds0 ps_9, ps_5, ps_7, ps_9
        psq_st    ps_8, 0(dst), 0, 0
        psq_st    ps_9, 8(dst), 1, 0
        addi      dst, dst, 0xc
        bdnz      loop
    }
#endif // clang-format on
}
