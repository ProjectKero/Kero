#include <dolphin/types.h>
#include "game/Message.h"

extern FontAtlasContext *g_activeFontAtlas;

/**
 * @note Address: 0x80137788
 * @note Size: 0x124
 * @note Match: 100% (fuzzy)
 *
 * Glyph-layout pass for a plain NUL-terminated string, used by DrawText
 * for the boot-screen UI labels (game/LayoutText.c's LayoutText is the
 * message-box variant). Walks printable ASCII (0x20-0x7E) and the extended
 * Latin-1 range (0xA0-0xFE) through 2 glyph-table banks, fills `glyphs`
 * with each character's {u, v, advance} and `params` with the atlas cell
 * size, writes the total advance width to `*widthOut`, and returns the
 * glyph count.
 *
 * NonMatching only because its .sdata2 int-to-float constant belongs to a
 * pool this file doesn't own; the code is byte-identical.
 */
s32 LayoutTextLine(char *text, GlyphMetric *glyphs, DrawGlyphParams *params, s32 *widthOut) {
    FontAtlasContext *atlas = g_activeFontAtlas;
    s32 c;
    s32 count;
    s32 width;

    if (atlas == NULL) {
        return 0;
    }

    if (params != NULL) {
        params->cellWidth = (f32) atlas->measureCellWidth;
        params->cellHeight = (f32) atlas->measureCellHeight;
        params->atlasCellWidth = atlas->atlasCellWidth;
        params->unkA = atlas->unk2A;
    }

    count = width = 0;

    while ((c = (u8) *text++) != 0) {
        if ((c >= 0x20 && c < 0x7F) || (c >= 0xA0 && c < 0xFF)) {
            if (atlas->glyphTable != NULL) {
                s32 base = (c < 0x80) ? 0x20 : 0x40;
                GlyphTableEntry *entry = atlas->glyphTable + (c - base);

                glyphs[count].u = entry->u * atlas->atlasCellWidth;
                glyphs[count].v = entry->v * atlas->atlasCellHeight;
                glyphs[count].advance = entry->advance;
                count++;
                width += entry->advance;
            }
        }
    }

    *widthOut = width;
    return count;
}
