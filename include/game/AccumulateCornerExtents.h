#ifndef _GAME_ACCUMULATECORNEREXTENTS
#define _GAME_ACCUMULATECORNEREXTENTS

#include <dolphin/types.h>
#include "game/PsVec.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* Folds 8 corners (24 floats, 3 per corner) into the running per-axis
 * minimum `pMin` and maximum `pMax` (each a Vec the caller seeds), a pair
 * of lanes at a time with the ps_sub / ps_sel idiom. The odd 3-float stride
 * against the 2-wide pairs means each value is visited twice, which min/max
 * tolerates.
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C). */
PSVEC_INLINE void AccumulateCornerExtents(register f32 *pCorners, register f32 *pMin, register f32 *pMax) {
    register s32 loopCount = 2;
    register f32 ps_7, ps_6, ps_5, ps_4, ps_3, ps_2, ps_1, ps_0;

    /* FIXME: asm with no C equivalent for non-MWCC builds. */
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l     ps_0, 0(pMin), 0, 0
        psq_l     ps_1, 8(pMin), 1, 0
        psq_l     ps_2, 0(pMax), 0, 0
        psq_l     ps_3, 8(pMax), 1, 0
        mtctr     loopCount
    loop:
        psq_l     ps_4, 0(pCorners), 0, 0
        psq_l     ps_5, 8(pCorners), 1, 0
        ps_sub    ps_6, ps_0, ps_4
        ps_sub    ps_7, ps_1, ps_5
        ps_sel    ps_0, ps_6, ps_4, ps_0
        ps_sel    ps_1, ps_7, ps_5, ps_1
        ps_sub    ps_6, ps_2, ps_4
        ps_sub    ps_7, ps_3, ps_5
        ps_sel    ps_2, ps_6, ps_2, ps_4
        psq_l     ps_4, 0xc(pCorners), 0, 0
        ps_sel    ps_3, ps_7, ps_3, ps_5
        psq_l     ps_5, 0x14(pCorners), 1, 0
        ps_sub    ps_6, ps_0, ps_4
        ps_sub    ps_7, ps_1, ps_5
        ps_sel    ps_0, ps_6, ps_4, ps_0
        ps_sel    ps_1, ps_7, ps_5, ps_1
        ps_sub    ps_6, ps_2, ps_4
        ps_sub    ps_7, ps_3, ps_5
        ps_sel    ps_2, ps_6, ps_2, ps_4
        psq_l     ps_4, 0x18(pCorners), 0, 0
        ps_sel    ps_3, ps_7, ps_3, ps_5
        psq_l     ps_5, 0x20(pCorners), 1, 0
        ps_sub    ps_6, ps_0, ps_4
        ps_sub    ps_7, ps_1, ps_5
        ps_sel    ps_0, ps_6, ps_4, ps_0
        ps_sel    ps_1, ps_7, ps_5, ps_1
        ps_sub    ps_6, ps_2, ps_4
        ps_sub    ps_7, ps_3, ps_5
        ps_sel    ps_2, ps_6, ps_2, ps_4
        psq_l     ps_4, 0x24(pCorners), 0, 0
        ps_sel    ps_3, ps_7, ps_3, ps_5
        psq_l     ps_5, 0x2c(pCorners), 1, 0
        ps_sub    ps_6, ps_0, ps_4
        addi      pCorners, pCorners, 0x30
        ps_sub    ps_7, ps_1, ps_5
        ps_sel    ps_0, ps_6, ps_4, ps_0
        ps_sub    ps_6, ps_2, ps_4
        ps_sel    ps_1, ps_7, ps_5, ps_1
        ps_sub    ps_7, ps_3, ps_5
        ps_sel    ps_2, ps_6, ps_2, ps_4
        ps_sel    ps_3, ps_7, ps_3, ps_5
        bdnz      loop
        psq_st    ps_0, 0(pMin), 0, 0
        psq_st    ps_1, 8(pMin), 1, 0
        psq_st    ps_2, 0(pMax), 0, 0
        psq_st    ps_3, 8(pMax), 1, 0
    }
#endif // clang-format on
}

#endif
