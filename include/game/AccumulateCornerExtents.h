#ifndef _GAME_ACCUMULATECORNEREXTENTS
#define _GAME_ACCUMULATECORNEREXTENTS

#include <dolphin/types.h>
#include "game/PsVec.h"

/* Folds the 8 corners at `pCorners` into the running per-axis minimum
 * `pMin` and maximum `pMax` (the caller seeds both) with the ps_sub / ps_sel
 * idiom: each corner is an {x, y} pair load plus a single z load, four
 * corners per pass of a two-pass loop. Used as a statement; the caller
 * declares `ps_0`..`ps_7` as register floats (ps_0/ps_1 the running
 * minimum, ps_2/ps_3 the maximum, ps_4/ps_5 the corner, ps_6/ps_7 the
 * differences) and passes `loopCount` holding 2. `pCorners` is advanced.
 * Asm: paired-single instructions have no C form. */
#ifdef __MWERKS__ // clang-format off
#define ACCUMULATE_CORNER_EXTENTS(pCorners, pMin, pMax, loopCount) \
    asm { \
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
    psq_st    ps_3, 8(pMax), 1, 0 \
    }
#else // clang-format on
/* As with ps_sel, a NaN difference keeps the old minimum but takes the
 * corner as the maximum. */
#define ACCUMULATE_CORNER_EXTENTS(pCorners, pMin, pMax, loopCount)       \
    do {                                                                \
        s32 i_, axis_;                                                  \
        for (i_ = 0; i_ < 8; i_++, pCorners++) {                        \
            for (axis_ = 0; axis_ < 3; axis_++) {                       \
                f32 c_ = (&(pCorners)->x)[axis_];                       \
                if ((&(pMin)->x)[axis_] - c_ >= 0.0f) {                 \
                    (&(pMin)->x)[axis_] = c_;                           \
                }                                                       \
                if (!((&(pMax)->x)[axis_] - c_ >= 0.0f)) {              \
                    (&(pMax)->x)[axis_] = c_;                           \
                }                                                       \
            }                                                           \
        }                                                               \
    } while (0)
#endif


#endif
