#include <dolphin/types.h>
#include "game/Message.h"
#include "game/RenderPipeline.h"
#include "game/TextLayout.h"

/* The font atlas text is laid out and drawn with. */
FontAtlasContext *g_activeFontAtlas;

/**
 * @note Address: 0x80137938
 * @note Size: 0x118
 * @note Match: 100% (fuzzy)
 *
 * The message-box text pipeline's glyph-layout pass (LayoutTextLine above
 * is the plain boot-screen-label variant). Walks `text` as a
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

/**
 * @note Address: 0x801378AC
 * @note Size: 0x8C
 * @note Match: 100.00% (fuzzy)
 *
 * A width-only sibling of LayoutTextLine: walks a NUL-terminated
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

/**
 * @note Address: 0x80137788
 * @note Size: 0x124
 * @note Match: 100% (fuzzy)
 *
 * Glyph-layout pass for a plain NUL-terminated string, used by DrawText
 * for the boot-screen UI labels (LayoutText below is the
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
