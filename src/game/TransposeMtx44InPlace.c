#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/TransposeMtx44InPlace.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x80140244
 * @note Size: 0x64
 * @note Match: 100%
 *
 * In-place sibling of game/MtxTranspose44.c (TransposeMtx44) - the exact same
 * paired-single 4x4 transpose shuffle, just with a single `mtx` argument used
 * as both the read source and write destination instead of separate
 * `dst`/`src`.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 */
void TransposeMtx44InPlace(register Mtx44 mtx) {
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7, ps_8, ps_9;

    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l      ps_0, 0(mtx), 0, 0
        psq_l      ps_2, 0x10(mtx), 0, 0
        psq_l      ps_4, 0x20(mtx), 0, 0
        psq_l      ps_6, 0x30(mtx), 0, 0
        ps_merge00 ps_8, ps_0, ps_2
        psq_l      ps_1, 8(mtx), 0, 0
        psq_l      ps_3, 0x18(mtx), 0, 0
        ps_merge00 ps_9, ps_4, ps_6
        psq_l      ps_5, 0x28(mtx), 0, 0
        psq_l      ps_7, 0x38(mtx), 0, 0
        psq_st     ps_8, 0(mtx), 0, 0
        ps_merge11 ps_8, ps_0, ps_2
        psq_st     ps_9, 8(mtx), 0, 0
        ps_merge11 ps_9, ps_4, ps_6
        psq_st     ps_8, 0x10(mtx), 0, 0
        ps_merge00 ps_8, ps_1, ps_3
        psq_st     ps_9, 0x18(mtx), 0, 0
        ps_merge00 ps_9, ps_5, ps_7
        psq_st     ps_8, 0x20(mtx), 0, 0
        ps_merge11 ps_8, ps_1, ps_3
        psq_st     ps_9, 0x28(mtx), 0, 0
        ps_merge11 ps_9, ps_5, ps_7
        psq_st     ps_8, 0x30(mtx), 0, 0
        psq_st     ps_9, 0x38(mtx), 0, 0
    }
#endif // clang-format on
}
