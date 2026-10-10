#include <dolphin/types.h>
#include "game/RotatePoint.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x8014052C
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Single-vector (non-looping) version of game/RotateVectors.c's per-point
 * math: rotates one packed vec3 direction vector (`src`) by the 3x3 part
 * of `mtx` only (3 row-pairs reloaded fresh, no loop to amortize them
 * across), with no translation added, writing the result to `dst`. Real
 * Gekko paired-single SIMD (m2c can't decode it), hand-transcribed
 * directly from disasm matching this project's existing asm-block idiom.
 *
 * Confirmed 3-arg (dst, src, mtx) signature via its call site (game/
 * OpSpawnActorFromDirectionVector.c, already landed, declaring this exact signature as an
 * extern). Part of the same small matrix-transform utility cluster at
 * 0x8014038C-0x80140570 as game/TransformPoints.c/
 * game/TransformAndNormalizeVectors.c/game/RotateVectors.c/
 * game/TransformPoint.c.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 */
void RotatePoint(register void *dst, register void *src, register void *mtx) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l     ps_0, 0(src), 0, 0
        psq_l     ps_2, 0(mtx), 0, 0
        psq_l     ps_3, 8(mtx), 0, 0
        ps_muls0  ps_4, ps_2, ps_0
        psq_l     ps_2, 0x10(mtx), 0, 0
        ps_muls0  ps_5, ps_3, ps_0
        psq_l     ps_3, 0x18(mtx), 0, 0
        psq_l     ps_1, 8(src), 1, 0
        ps_madds1 ps_4, ps_2, ps_0, ps_4
        psq_l     ps_2, 0x20(mtx), 0, 0
        ps_madds1 ps_5, ps_3, ps_0, ps_5
        psq_l     ps_3, 0x28(mtx), 0, 0
        ps_madds0 ps_4, ps_2, ps_1, ps_4
        ps_madds0 ps_5, ps_3, ps_1, ps_5
        psq_st    ps_4, 0(dst), 0, 0
        psq_st    ps_5, 8(dst), 1, 0
    }
#endif // clang-format on
}
