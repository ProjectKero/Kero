#ifndef GAME_DRAWCOLOREDQUADATCORNERS_H
#define GAME_DRAWCOLOREDQUADATCORNERS_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"

void DrawColoredQuadAtCorners(TexturedRect *uvRect, s16 depth, u32 color, s32 x0, s32 y0, s32 x1, s32 y1);

#endif
