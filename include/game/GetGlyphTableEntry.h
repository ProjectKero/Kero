#ifndef GAME_GETGLYPHTABLEENTRY
#define GAME_GETGLYPHTABLEENTRY

#include <dolphin/types.h>
#include "game/Message.h"
#include "game/RenderPipeline.h"

GlyphTableEntry *GetGlyphTableEntry(FontAtlasContext *atlas, s32 charCode);

#endif
