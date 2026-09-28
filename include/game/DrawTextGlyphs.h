#ifndef _GAME_DRAWTEXTGLYPHS
#define _GAME_DRAWTEXTGLYPHS

#include <dolphin/types.h>
#include "game/Message.h"

void DrawTextCenteredInBox(u32 colorInt, char *text, s32 boxWidth, s32 boxHeight, s32 unused, f32 x, f32 y, f32 depth);
void DrawTextGlyphs(u32 colorInt, char *text, s32 styleId, f32 x, f32 y, f32 scale);
void DrawGlyphQuadsForAtlas(FontAtlasContext *atlas, DrawGlyphParams *params, s32 colorInt, GlyphMetric *glyphs, s32 count, f32 x, f32 y, f32 depth);

#endif
