#ifndef GAME_FONTATLAS_H
#define GAME_FONTATLAS_H

#include <dolphin/types.h>
#include "game/Font.h"
#include "game/TexBindingCache.h"

/* The font atlases: ResetFontAtlas loads and binds the texture and
 * returns whether it fit in the texture cache. */
BOOL ResetFontAtlas(FontAtlasContext *atlas);
void SetFontAtlasGlyphTable(FontAtlasContext *atlas, GlyphTableEntry *glyphTable, u16 *sjisGlyphs, u16 *sjisExtGlyphs);
BOOL InitFontAtlas(FontAtlasContext *atlas, TexImageDesc *image, s32 size, s32 cellWidth, s32 cellHeight, s32 sizingMode);

/* Looks up `code`'s cell in `atlas`, writing its texel x/y to `cell`. */
void LookupGlyphCell(FontAtlasContext *atlas, s32 code, s16 *cell);

/* The font atlas text is laid out and drawn with. */
extern FontAtlasContext *g_activeFontAtlas;

s32 LayoutTextLine(char *text, GlyphMetric *glyphs, DrawGlyphParams *params, s32 *widthOut);
s32 ComputeTextLineWidth(const char *str);
s32 LayoutText(const char *text, GlyphMetric *glyphs, DrawGlyphParams *outParams);

GlyphTableEntry *GetGlyphTableEntry(FontAtlasContext *atlas, s32 charCode);

#endif
