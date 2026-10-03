#ifndef GAME_DRAWSCALERECORDBANNER
#define GAME_DRAWSCALERECORDBANNER

#include <dolphin/types.h>
#include "game/ScaleRecord.h"
#include "game/DrawFloatUvRectQuad.h"

void DrawScaleRecordBanner(ScaleRecord *record, void *texture, FloatUvUvCorners *uvRects, s32 quadCount, f32 depth);

#endif
