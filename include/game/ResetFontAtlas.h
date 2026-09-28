#ifndef _GAME_RESETFONTATLAS
#define _GAME_RESETFONTATLAS

#include <dolphin/types.h>
#include "game/Message.h"

/* The font atlases: ResetFontAtlas loads and binds the texture and
 * returns whether it fit in the texture cache. */
BOOL ResetFontAtlas(FontAtlasContext *atlas);
void SetFontAtlasGlyphTable(FontAtlasContext *atlas, GlyphTableEntry *glyphTable, s32 unk10, s32 unk14);
BOOL InitFontAtlas(FontAtlasContext *atlas, TexImageDesc *image, s32 size, s32 cellWidth, s32 cellHeight, s32 sizingMode);

#endif
