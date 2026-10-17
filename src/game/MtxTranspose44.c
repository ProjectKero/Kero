#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/MtxTranspose44.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x801401E0
 * @note Size: 0x64
 * @note Match: 100%
 *
 * A 4x4-matrix transpose-shaped shuffle: reads 4 paired-single rows from
 * `src` and, via ps_merge00 (take both ps0 halves) / ps_merge11 (take
 * both ps1 halves), interleaves them into `dst` - the classic
 * paired-single 4x4 transpose idiom (2x2 block transpose applied to
 * each of the 4 row-pairs). Real dst buffer is a full 4x4 (0x40 bytes,
 * Mtx44), NOT a 3x4 Mtx (0x30 bytes) - confirmed via disasm (writes 16
 * floats at offsets 0x0/0x8/../0x38). Called from game/RenderPipeline.c
 * as `TransposeMtx44(dst, src)` to build camera/texture matrices from
 * g_renderState+0x80/+0x1190/+0xB40-relative source data (itself not yet
 * modeled). Hand-transcribed directly from disasm, not derived - `register f32 ps_N` locals let MWCC's own
 * allocator pick the physical f-regs, matching the project's existing
 * asm-block idiom (dolphin/gx/GXTransform.c).
 *
 * Asm: written with paired-single loads and merges; MWCC compiles a C
 * transpose to scalar loads and stores instead.
 */
void TransposeMtx44(register Mtx44 dst, register void *src) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8, ps_9;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l      ps_0, 0(src), 0, 0
        psq_l      ps_2, 0x10(src), 0, 0
        psq_l      ps_4, 0x20(src), 0, 0
        psq_l      ps_6, 0x30(src), 0, 0
        ps_merge00 ps_8, ps_0, ps_2
        psq_l      ps_1, 8(src), 0, 0
        psq_l      ps_3, 0x18(src), 0, 0
        ps_merge00 ps_9, ps_4, ps_6
        psq_l      ps_5, 0x28(src), 0, 0
        psq_l      ps_7, 0x38(src), 0, 0
        psq_st     ps_8, 0(dst), 0, 0
        ps_merge11 ps_8, ps_0, ps_2
        psq_st     ps_9, 8(dst), 0, 0
        ps_merge11 ps_9, ps_4, ps_6
        psq_st     ps_8, 0x10(dst), 0, 0
        ps_merge00 ps_8, ps_1, ps_3
        psq_st     ps_9, 0x18(dst), 0, 0
        ps_merge00 ps_9, ps_5, ps_7
        psq_st     ps_8, 0x20(dst), 0, 0
        ps_merge11 ps_8, ps_1, ps_3
        psq_st     ps_9, 0x28(dst), 0, 0
        ps_merge11 ps_9, ps_5, ps_7
        psq_st     ps_8, 0x30(dst), 0, 0
        psq_st     ps_9, 0x38(dst), 0, 0
    }
#else
    const f32 (*in)[4] = src;
    f32 tmp[4][4];
    s32 row, col;

    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            tmp[col][row] = in[row][col];
        }
    }
    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            dst[row][col] = tmp[row][col];
        }
    }
#endif // clang-format on
}
