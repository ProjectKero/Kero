#ifndef _GAME_RESETFONTATLAS
#define _GAME_RESETFONTATLAS

#include <dolphin/types.h>
#include "game/Message.h"
#include "game/RenderPipeline.h"

/* The font atlases: ResetFontAtlas loads and binds the texture and
 * returns whether it fit in the texture cache. */
BOOL ResetFontAtlas(FontAtlasContext *atlas);
void SetFontAtlasGlyphTable(FontAtlasContext *atlas, GlyphTableEntry *glyphTable, u16 *sjisGlyphs, u16 *sjisExtGlyphs);
BOOL InitFontAtlas(FontAtlasContext *atlas, TexImageDesc *image, s32 size, s32 cellWidth, s32 cellHeight, s32 sizingMode);

#endif
