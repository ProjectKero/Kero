#ifndef _GAME_ACCUMULATECORNEREXTENTS
#define _GAME_ACCUMULATECORNEREXTENTS

#include <dolphin/types.h>
#include "game/PsVec.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/* The fold itself, for a caller that writes its own asm block: `ps_0`..`ps_7`
 * are register floats the caller declares (ps_0/ps_1 the running minimum,
 * ps_2/ps_3 the maximum, ps_4/ps_5 the corner, ps_6/ps_7 the differences)
 * and `loopCount` a register holding 2. */
#define ACCUMULATE_CORNER_EXTENTS(pCorners, pMin, pMax, loopCount) \
    psq_l     ps_0, 0(pMin), 0, 0 ; \
    psq_l     ps_1, 8(pMin), 1, 0 ; \
    psq_l     ps_2, 0(pMax), 0, 0 ; \
    psq_l     ps_3, 8(pMax), 1, 0 ; \
    mtctr     loopCount ; \
    loop: psq_l     ps_4, 0(pCorners), 0, 0 ; \
    psq_l     ps_5, 8(pCorners), 1, 0 ; \
    ps_sub    ps_6, ps_0, ps_4 ; \
    ps_sub    ps_7, ps_1, ps_5 ; \
    ps_sel    ps_0, ps_6, ps_4, ps_0 ; \
    ps_sel    ps_1, ps_7, ps_5, ps_1 ; \
    ps_sub    ps_6, ps_2, ps_4 ; \
    ps_sub    ps_7, ps_3, ps_5 ; \
    ps_sel    ps_2, ps_6, ps_2, ps_4 ; \
    psq_l     ps_4, 0xc(pCorners), 0, 0 ; \
    ps_sel    ps_3, ps_7, ps_3, ps_5 ; \
    psq_l     ps_5, 0x14(pCorners), 1, 0 ; \
    ps_sub    ps_6, ps_0, ps_4 ; \
    ps_sub    ps_7, ps_1, ps_5 ; \
    ps_sel    ps_0, ps_6, ps_4, ps_0 ; \
    ps_sel    ps_1, ps_7, ps_5, ps_1 ; \
    ps_sub    ps_6, ps_2, ps_4 ; \
    ps_sub    ps_7, ps_3, ps_5 ; \
    ps_sel    ps_2, ps_6, ps_2, ps_4 ; \
    psq_l     ps_4, 0x18(pCorners), 0, 0 ; \
    ps_sel    ps_3, ps_7, ps_3, ps_5 ; \
    psq_l     ps_5, 0x20(pCorners), 1, 0 ; \
    ps_sub    ps_6, ps_0, ps_4 ; \
    ps_sub    ps_7, ps_1, ps_5 ; \
    ps_sel    ps_0, ps_6, ps_4, ps_0 ; \
    ps_sel    ps_1, ps_7, ps_5, ps_1 ; \
    ps_sub    ps_6, ps_2, ps_4 ; \
    ps_sub    ps_7, ps_3, ps_5 ; \
    ps_sel    ps_2, ps_6, ps_2, ps_4 ; \
    psq_l     ps_4, 0x24(pCorners), 0, 0 ; \
    ps_sel    ps_3, ps_7, ps_3, ps_5 ; \
    psq_l     ps_5, 0x2c(pCorners), 1, 0 ; \
    ps_sub    ps_6, ps_0, ps_4 ; \
    addi      pCorners, pCorners, 0x30 ; \
    ps_sub    ps_7, ps_1, ps_5 ; \
    ps_sel    ps_0, ps_6, ps_4, ps_0 ; \
    ps_sub    ps_6, ps_2, ps_4 ; \
    ps_sel    ps_1, ps_7, ps_5, ps_1 ; \
    ps_sub    ps_7, ps_3, ps_5 ; \
    ps_sel    ps_2, ps_6, ps_2, ps_4 ; \
    ps_sel    ps_3, ps_7, ps_3, ps_5 ; \
    bdnz      loop ; \
    psq_st    ps_0, 0(pMin), 0, 0 ; \
    psq_st    ps_1, 8(pMin), 1, 0 ; \
    psq_st    ps_2, 0(pMax), 0, 0 ; \
    psq_st    ps_3, 8(pMax), 1, 0

/* Folds 8 corners into the running per-axis minimum `pMin` and maximum
 * `pMax` (the caller seeds both), a pair
 * with the ps_sub / ps_sel idiom: each corner is an {x, y} pair load plus a
 * single z load, four corners per pass of the loop.
 * Asm: paired-single instructions have no C form. */
PSVEC_INLINE void AccumulateCornerExtents(register Vec *pCorners, register Vec *pMin, register Vec *pMax) {
    register s32 loopCount = 2;
    register f32 ps_0, ps_1, ps_2, ps_3, ps_4, ps_5, ps_6, ps_7;

#ifdef __MWERKS__ // clang-format off
    ASM {
        ACCUMULATE_CORNER_EXTENTS(pCorners, pMin, pMax, loopCount)
    }
#else // clang-format on
    s32 i;
    s32 axis;

    /* As with ps_sel, a NaN difference keeps the old minimum but takes the
     * corner as the maximum. */
    for (i = 0; i < 8; i++, pCorners++) {
        for (axis = 0; axis < 3; axis++) {
            f32 c = (&pCorners->x)[axis];

            if ((&pMin->x)[axis] - c >= 0.0f) {
                (&pMin->x)[axis] = c;
            }
            if (!((&pMax->x)[axis] - c >= 0.0f)) {
                (&pMax->x)[axis] = c;
            }
        }
    }
#endif
}

#endif
