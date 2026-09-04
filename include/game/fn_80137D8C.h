#ifndef _GAME_FN_80137D8C
#define _GAME_FN_80137D8C

#include <dolphin/types.h>
#include "game/Message.h"

/* Not yet landed (real address 0x80137D8C, size 0xA0, sits right after the
 * already-landed fn_80137D7C in game/sweep/sweep_80137D7C.c). Both real
 * call sites are in game/MaybeInitTextStringData.c: fn_80137D8C(atlas,
 * decompressedGlyphData, glyphDataSize, cellWidth, cellHeight, arg6) -
 * likely builds/binds the atlas's real GX texture object from the raw
 * decompressed glyph pixel data and records the atlas cell size (see
 * FontAtlasContext's own atlasCellWidth/atlasCellHeight/textureId fields
 * in game/Message.h) but the body itself is unconfirmed - treated as an
 * opaque real function for now, same as fn_800A112C. */
void fn_80137D8C(FontAtlasContext *atlas, void *data, s32 size, s32 arg4, s32 arg5, s32 arg6);

#endif
