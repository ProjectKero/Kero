#ifndef _GAME_DRAWOFFSETQUAD
#define _GAME_DRAWOFFSETQUAD

#include <dolphin/types.h>
#include "game/DrawQuad.h"

void DrawQuadOffsetX(TexturedRect *rect, s16 depth, s32 dx);
void DrawQuadOffsetXY(TexturedRect *rect, s16 depth, s32 dx, s32 dy);
void DrawQuadOffsetY(TexturedRect *rect, s16 depth, s32 dy);
void DrawQuadOffsetXU(TexturedRect *rect, s16 depth, s32 dx, s32 du);
void DrawQuadOffsetXYU(TexturedRect *rect, s16 depth, s32 dx, s32 dy, s32 du);
void DrawColoredQuadOffset(TexturedRect *rect, s16 depth, u32 color, s32 dx, s32 dy);

#endif
