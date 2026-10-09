#ifndef GAME_DRAWTEXTBANNERQUADRUNS_H
#define GAME_DRAWTEXTBANNERQUADRUNS_H

#include <dolphin/types.h>
#include "game/DrawFloatUvRectQuad.h"

void DrawTextBannerQuadRuns(void *ctx, s32 texture, FloatUvUvCorners *uvA, s32 countA, FloatUvUvCorners *uvB, s32 countB, f32 depth);

#endif
