#ifndef GAME_TEXTLAYOUT_H
#define GAME_TEXTLAYOUT_H

#include <dolphin/types.h>
#include "game/Font.h"
#include "game/RenderPipeline.h"

/* The font atlas text is laid out and drawn with. */
extern FontAtlasContext *g_activeFontAtlas;

s32 LayoutTextLine(char *text, GlyphMetric *glyphs, DrawGlyphParams *params, s32 *widthOut);
s32 ComputeTextLineWidth(const char *str);
s32 LayoutText(const char *text, GlyphMetric *glyphs, DrawGlyphParams *outParams);

GlyphTableEntry *GetGlyphTableEntry(FontAtlasContext *atlas, s32 charCode);

#endif
