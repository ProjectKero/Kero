#ifndef GAME_TEXTLAYOUT_H
#define GAME_TEXTLAYOUT_H

#include <dolphin/types.h>
#include "game/Message.h"

s32 LayoutTextLine(char *text, GlyphMetric *glyphs, DrawGlyphParams *params, s32 *widthOut);
s32 ComputeTextLineWidth(const char *str);
s32 LayoutText(const char *text, GlyphMetric *glyphs, DrawGlyphParams *outParams);

#endif
