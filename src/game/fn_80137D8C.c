#include <dolphin/types.h>
#include <string.h>
#include "game/fn_80137D8C.h"

/**
 * @note Address: 0x80137D8C
 * @note Size: 0xA0
 *
 * Real body of the previously-opaque fn_80137D8C: zero-initializes
 * `atlas` (the full 0x30-byte FontAtlasContext), then fills in
 * measureCellWidth/measureCellHeight/sizingMode (OR'd with 0x2000) and
 * the +0x8 word (still unconfirmed - kept as a raw offset) from its own
 * arguments, and records `data` itself into the entry (+0x20) field. If
 * `data` is non-NULL, reads its own first 2 u16s as textureWidth/
 * textureHeight, and derives a per-row glyph count (textureWidth /
 * cellWidth) into the byte at +0x5 - previously undocumented, sits
 * inside FontAtlasContext's own `pad4` gap; real name/meaning still
 * unconfirmed beyond this formula, kept as a raw offset here rather
 * than widening the shared struct on unconfirmed evidence. Returns
 * whether `data` was non-NULL.
 *
 * Only confirmed caller: game/InitTextStringData.c (twice, once per
 * font atlas).
 *
 * @note Match: 100% (TRUE)
 */
s32 fn_80137D8C(FontAtlasContext *atlas, void *data, s32 size, s32 arg4, s32 arg5, s32 arg6) {
    u8 *raw = (u8 *) atlas;

    memset(atlas, 0, 0x30);

    atlas->measureCellWidth = (u16) arg4;
    atlas->measureCellHeight = (u16) arg5;
    atlas->sizingMode = (u16) arg6 | 0x2000;
    *(s32 *) (raw + 0x8) = size;
    atlas->entry = data;

    if (atlas->entry != NULL) {
        atlas->textureWidth = *(u16 *) atlas->entry;
        atlas->textureHeight = *(u16 *) ((u8 *) atlas->entry + 2);
        raw[5] = (u8) (atlas->textureWidth / arg4);
    }

    return atlas->entry != NULL;
}
