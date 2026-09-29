#ifndef GAME_DRAWQUADATCORNERS_H
#define GAME_DRAWQUADATCORNERS_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"

void DrawQuadAtPointsF(TexturedRect *uvRect, s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3, f32 depth);
void DrawQuadAtPoints(TexturedRect *uvRect, s16 depth, s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3);
void DrawQuadAtCorners(TexturedRect *uvRect, s16 depth, s32 x0, s32 y0, s32 x1, s32 y1);

#endif
