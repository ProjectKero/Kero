#ifndef GAME_DRAWSCALERECORDQUADRUNS_H
#define GAME_DRAWSCALERECORDQUADRUNS_H

#include <dolphin/types.h>
#include "game/DrawFloatUvRectQuad.h"

void DrawScaleRecordQuadRuns(void *ctx, s32 texture, FloatUvUvCorners *uvA, s32 countA, FloatUvUvCorners *uvB, s32 countB, f32 depth);

#endif
