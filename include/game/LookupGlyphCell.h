#ifndef _GAME_LOOKUPGLYPHCELL
#define _GAME_LOOKUPGLYPHCELL

#include <dolphin/types.h>
#include "game/Message.h"

/* Looks up `code`'s cell in `atlas`, writing its texel x/y to `cell`. */
void LookupGlyphCell(FontAtlasContext *atlas, s32 code, s16 *cell);

#endif
