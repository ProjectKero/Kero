#ifndef GAME_FN_800A4ED8_H
#define GAME_FN_800A4ED8_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"

/* Undecompiled sibling of DrawQuadAtCorners/DrawColoredQuadAtCorners (see
 * game/sweep_data/sweep_data_8016A5F8.c's own lbl_8016C348 comment and
 * game/fn_8006DEA4.c's own top comment) - takes all 4 corners explicitly
 * (rather than assuming an axis-aligned box from 2 corners like its
 * siblings), evidenced by fn_8006DEA4's own call site passing 8 distinct
 * coordinate values that decompose into exactly 4 (x,y) pairs. Not
 * independently decompiled yet - real body/name unconfirmed. */
void fn_800A4ED8(TexturedRect *rect, s16 depth, s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3);

#endif
