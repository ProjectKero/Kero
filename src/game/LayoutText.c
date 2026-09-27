#include <dolphin/types.h>
#include "game/Message.h"
#include "game/LayoutText.h"

extern FontAtlasContext *g_activeFontAtlas;

/**
 * @note Address: 0x80137938
 * @note Size: 0x118
 * @note Match: 100% (fuzzy)
 *
 * The message-box text pipeline's glyph-layout pass (game/LayoutTextLine.c's
 * LayoutTextLine is the plain boot-screen-label variant). Walks `text` as a
 * byte string with the same printable-range test as LayoutTextLine
 * (0x20-0x7E or 0xA0-0xFE, via 2 glyph-table banks), but it accumulates no
 * width, NULL-checks `outParams`, and skips glyphs whose advance is 0.
 *
 * NonMatching only because its .sdata2 int-to-float constant belongs to a
 * pool this file doesn't own; the code is byte-identical.
 */
s32 LayoutText(const char *text, GlyphMetric *glyphs, DrawGlyphParams *outParams) {
    FontAtlasContext *atlas = g_activeFontAtlas;
    s32 c;
    s32 count;

    if (atlas == NULL) {
        return 0;
    }

    if (outParams != NULL) {
        outParams->cellWidth = (f32) atlas->measureCellWidth;
        outParams->cellHeight = (f32) atlas->measureCellHeight;
        outParams->atlasCellWidth = atlas->atlasCellWidth;
        outParams->unkA = atlas->unk2A;
    }

    count = 0;

    while ((c = (u8) *text++) != 0) {
        if ((c >= 0x20 && c < 0x7F) || (c >= 0xA0 && c < 0xFF)) {
            if (atlas->glyphTable != NULL) {
                s32 base = (c < 0x80) ? 0x20 : 0x40;
                GlyphTableEntry *entry = atlas->glyphTable + (c - base);

                if (entry->advance != 0) {
                    count++;
                    glyphs->u = entry->u * atlas->atlasCellWidth;
                    glyphs->v = entry->v * atlas->atlasCellHeight;
                    glyphs->advance = entry->advance;
                    glyphs++;
                }
            }
        }
    }

    return count;
}
