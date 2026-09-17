#ifndef _GAME_FN_8012DA44
#define _GAME_FN_8012DA44

#include <dolphin/types.h>

/* Real return type is void*, not void - the previously-existing local
 * extern dropped it entirely (a real bug, found and fixed while landing
 * game/ResetFontAtlas.c: that function's own real disasm stores this
 * call's r3 result into its own FontAtlasContext.fontTexHandle field).
 * game/ParseResourceBlobAndComputeBounds.c's own call site already discards the result, so this
 * doesn't change its codegen - just corrects the signature. */
void *fn_8012DA44(void *texCacheBase, void *entryPlus0x20, void *entry);

#endif
