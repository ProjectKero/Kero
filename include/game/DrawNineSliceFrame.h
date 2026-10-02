#ifndef GAME_DRAWNINESLICEFRAME_H
#define GAME_DRAWNINESLICEFRAME_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"

/* A screen-space rectangle in pixels. */
typedef struct ScreenRect {
    s16 x0, y0, x1, y1;
} ScreenRect;

void DrawNineSliceFrame(ScreenRect *rect, s32 depth, s32 title);
void DrawNineSliceTitleOrnaments(s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3, s32 depth);

#endif
