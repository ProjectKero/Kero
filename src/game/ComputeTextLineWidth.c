#include <dolphin/types.h>
#include "game/Message.h"
#include "game/ComputeTextLineWidth.h"

extern FontAtlasContext *g_activeFontAtlas;

/**
 * @note Address: 0x801378AC
 * @note Size: 0x8C
 * @note Match: 100.00% (fuzzy)
 *
 * A width-only sibling of game/LayoutTextLine.c: walks a NUL-terminated
 * string, summing each printable character's own glyph-table advance byte
 * (same printable-ASCII/extended-Latin-1 range check and
 * glyphTable/base/stride shape as LayoutTextLine, but skips glyphs whose
 * advance byte is exactly 0). Returns 0 immediately if there is no active
 * font atlas. Real signature/return-as-pixel-width usage already confirmed
 * via game/DrawPicwickFrogsTab.c's own real caller
 * (`ComputeTextLineWidth(namePtr) + 0x55`, positioning a bio string after a
 * name's own measured width). Real function name unconfirmed.
 */
s32 ComputeTextLineWidth(const char *str) {
    FontAtlasContext *atlas = g_activeFontAtlas;
    GlyphTableEntry *table;
    s32 c;
    s32 width;

    if (atlas == NULL) {
        return 0;
    }

    width = 0;

    while ((c = (u8) *str++) != 0) {
        if ((c >= 0x20 && c < 0x7F) || (c >= 0xA0 && c < 0xFF)) {
            table = atlas->glyphTable;
            if (table != NULL) {
                s32 base = (c < 0x80) ? 0x20 : 0x40;
                u8 advance = table[c - base].advance;
                if (advance != 0) {
                    width += advance;
                }
            }
        }
    }

    return width;
}
