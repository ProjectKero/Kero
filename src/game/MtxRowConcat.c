#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/MtxRowConcat.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x801402A8
 * @note Size: 0xE4
 * @note Match: 100% (fuzzy)
 *
 * A 4x4-matrix "concat"-shaped operation: `heldMtx` (r5, read once as 4
 * paired-single rows) is combined with each row of `rowSrc` (r4, read 4
 * floats per output row) via the standard row-vector*matrix
 * multiply-accumulate idiom (ps_muls0/ps_madds0/ps_madds1), writing 4
 * output rows to `dst` (r3). NOT the SDK's own PSMTXConcat (checked
 * against pikmin2's real src/Dolphin/mtx/mtx.c - that one operates on
 * 3x4 Mtx (0x30 bytes) with an interleaved/scheduled instruction order
 * and a `Unit01` constant; this one is unscheduled/sequential and
 * operates on 4x4 (0x40-byte) matrices, e.g. Mtx44) - likely a
 * game-specific utility, real name unconfirmed. Called from game/
 * DrawEngineFlush.c and game/DrawItemListSetup.c as
 * `ConcatMtx44(dst, rowSrc, heldMtx)` (their own `base`/`src` parameter
 * names refer to rowSrc/heldMtx respectively - kept for call-site
 * consistency, not renamed here). Hand-transcribed directly from disasm
 * (real Gekko paired-single SIMD, m2c can't decode it - see
 * kero_ps_math_asm_blocks memory), not derived - `register f32 ps_N`
 * locals let MWCC's own allocator pick the physical f-regs, matching the
 * project's existing asm-block idiom (dolphin/gx/GXTransform.c).
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 */
void ConcatMtx44(register void *dst, register void *rowSrc, register void *heldMtx) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8, ps_9, ps_10, ps_11;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l     ps_0, 0(heldMtx), 0, 0
        psq_l     ps_8, 0(rowSrc), 0, 0
        psq_l     ps_1, 8(heldMtx), 0, 0
        ps_muls0  ps_10, ps_0, ps_8
        psq_l     ps_2, 0x10(heldMtx), 0, 0
        ps_muls0  ps_11, ps_1, ps_8
        psq_l     ps_3, 0x18(heldMtx), 0, 0
        psq_l     ps_4, 0x20(heldMtx), 0, 0
        ps_madds1 ps_10, ps_2, ps_8, ps_10
        ps_madds1 ps_11, ps_3, ps_8, ps_11
        psq_l     ps_9, 8(rowSrc), 0, 0
        psq_l     ps_5, 0x28(heldMtx), 0, 0
        ps_madds0 ps_10, ps_4, ps_9, ps_10
        psq_l     ps_6, 0x30(heldMtx), 0, 0
        ps_madds0 ps_11, ps_5, ps_9, ps_11
        psq_l     ps_7, 0x38(heldMtx), 0, 0
        ps_madds1 ps_10, ps_6, ps_9, ps_10
        psq_l     ps_8, 0x10(rowSrc), 0, 0
        ps_madds1 ps_11, ps_7, ps_9, ps_11
        psq_l     ps_9, 0x18(rowSrc), 0, 0
        psq_st    ps_10, 0(dst), 0, 0
        ps_muls0  ps_10, ps_0, ps_8
        psq_st    ps_11, 8(dst), 0, 0
        ps_muls0  ps_11, ps_1, ps_8
        ps_madds1 ps_10, ps_2, ps_8, ps_10
        ps_madds1 ps_11, ps_3, ps_8, ps_11
        psq_l     ps_8, 0x20(rowSrc), 0, 0
        ps_madds0 ps_10, ps_4, ps_9, ps_10
        ps_madds0 ps_11, ps_5, ps_9, ps_11
        ps_madds1 ps_10, ps_6, ps_9, ps_10
        ps_madds1 ps_11, ps_7, ps_9, ps_11
        psq_l     ps_9, 0x28(rowSrc), 0, 0
        psq_st    ps_10, 0x10(dst), 0, 0
        ps_muls0  ps_10, ps_0, ps_8
        psq_st    ps_11, 0x18(dst), 0, 0
        ps_muls0  ps_11, ps_1, ps_8
        ps_madds1 ps_10, ps_2, ps_8, ps_10
        ps_madds1 ps_11, ps_3, ps_8, ps_11
        psq_l     ps_8, 0x30(rowSrc), 0, 0
        ps_madds0 ps_10, ps_4, ps_9, ps_10
        ps_madds0 ps_11, ps_5, ps_9, ps_11
        ps_madds1 ps_10, ps_6, ps_9, ps_10
        ps_madds1 ps_11, ps_7, ps_9, ps_11
        psq_l     ps_9, 0x38(rowSrc), 0, 0
        psq_st    ps_10, 0x20(dst), 0, 0
        ps_muls0  ps_10, ps_0, ps_8
        psq_st    ps_11, 0x28(dst), 0, 0
        ps_muls0  ps_11, ps_1, ps_8
        ps_madds1 ps_10, ps_2, ps_8, ps_10
        ps_madds1 ps_11, ps_3, ps_8, ps_11
        ps_madds0 ps_10, ps_4, ps_9, ps_10
        ps_madds0 ps_11, ps_5, ps_9, ps_11
        ps_madds1 ps_10, ps_6, ps_9, ps_10
        ps_madds1 ps_11, ps_7, ps_9, ps_11
        psq_st    ps_10, 0x30(dst), 0, 0
        psq_st    ps_11, 0x38(dst), 0, 0
    }
#endif // clang-format on
}
