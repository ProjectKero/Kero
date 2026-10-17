#include <dolphin/types.h>
#include "game/Font.h"
#include "game/GetGlyphTableEntry.h"
#include "game/RenderPipeline.h"
#include "game/TextLayout.h"

/* The font atlas text is laid out and drawn with. */
FontAtlasContext *g_activeFontAtlas;

/**
 * @note Address: 0x80137938
 * @note Size: 0x118
 * @note Match: 100%
 *
 * The message-box text pipeline's glyph-layout pass (LayoutTextLine above
 * is the plain boot-screen-label variant). Walks `text` as a
 * byte string with the same printable-range test as LayoutTextLine
 * (0x20-0x7E or 0xA0-0xFE, via 2 glyph-table banks), but it accumulates no
 * width, NULL-checks `outParams`, and skips glyphs whose advance is 0.
 */
s32 LayoutText(const char *text, GlyphMetric *glyphs, DrawGlyphParams *outParams) {
    FontAtlasContext *atlas = g_activeFontAtlas;
    s32 c;
    s32 count;

    if (atlas == NULL) {
        return 0;
    }

    if (outParams != NULL) {
        outParams->cellWidth = atlas->measureCellWidth;
        outParams->cellHeight = atlas->measureCellHeight;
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
 * @note Match: 100%
 *
 * A width-only sibling of LayoutTextLine: walks a NUL-terminated string,
 * summing each printable character's own glyph-table advance byte (same
 * printable-ASCII/extended-Latin-1 range check and glyphTable/base/stride
 * shape as LayoutTextLine, but skips glyphs whose advance byte is exactly 0).
 * Returns 0 immediately if there is no active font atlas.
 * signature/return-as-pixel-width usage already confirmed via
 * DrawPicwickFrogsTab's own real caller (`ComputeTextLineWidth(namePtr) +
 * 0x55`, positioning a bio string after a name's own measured width).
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
 * @note Match: 100%
 *
 * Glyph-layout pass for a plain NUL-terminated string, used by DrawText
 * for the boot-screen UI labels (LayoutText below is the
 * message-box variant). Walks printable ASCII (0x20-0x7E) and the extended
 * Latin-1 range (0xA0-0xFE) through 2 glyph-table banks, fills `glyphs`
 * with each character's {u, v, advance} and `params` with the atlas cell
 * size, writes the total advance width to `*widthOut`, and returns the
 * glyph count.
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
        params->cellWidth = atlas->measureCellWidth;
        params->cellHeight = atlas->measureCellHeight;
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

/**
 * @note Address: 0x80137734
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Returns `charCode`'s entry in `atlas`'s glyph table, or NULL if the
 * character is outside the printable-ASCII (0x20-0x7E) and extended
 * Latin-1 (0xA0-0xFE) ranges or no glyph table is loaded. Callers:
 * game/TypewriterText.c's UpdateTypewriterText and game/WidgetRecords.c's
 * AdvanceMessageTypewriter. LayoutText, LayoutTextLine and
 * ComputeTextLineWidth repeat the same lookup inline rather than calling
 * this.
 */
GlyphTableEntry *GetGlyphTableEntry(FontAtlasContext *atlas, s32 charCode) {
    s32 base;
    if ((charCode >= 0x20 && charCode < 0x7F) || (charCode >= 0xA0 && charCode < 0xFF)) {
        if (atlas->glyphTable != NULL) {
            base = (charCode < 0x80) ? 0x20 : 0x40;
            return atlas->glyphTable + (charCode - base);
        }
    }
    return NULL;
}
