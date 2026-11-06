#include <dolphin/types.h>
#include <string.h>
#include <stddef.h>

#include "game/Font.h"
#include "game/FontAtlas.h"
#include "game/RenderPipelineState.h"
#include "game/TexBindingCache.h"
#include "game/DrawItemList.h"
#include "game/TexCacheEntries.h"

/**
 * @note Address: 0x80137D8C
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * Clears `atlas` and sets it up for the font texture `image` (`size`
 * bytes) with `cellWidth` x `cellHeight` glyph cells; sizingMode gets bit
 * 0x2000. With an image, also records the texture's size and how many
 * cells fit in a row. Returns whether there was an image.
 */
BOOL InitFontAtlas(FontAtlasContext *atlas, TexImageDesc *image, s32 size, s32 cellWidth, s32 cellHeight, s32 sizingMode) {
    memset(atlas, 0, sizeof(FontAtlasContext));

    atlas->measureCellWidth = cellWidth;
    atlas->measureCellHeight = cellHeight;
    atlas->sizingMode = (u16) sizingMode | 0x2000;
    atlas->imageSize = size;
    atlas->image = image;

    if (atlas->image != NULL) {
        atlas->textureWidth = atlas->image->width;
        atlas->textureHeight = atlas->image->height;
        atlas->cellsPerRow = atlas->textureWidth / cellWidth;
    }

    return atlas->image != NULL;
}

/**
 * @note Address: 0x80137D7C
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Sets `atlas`'s glyph table and the two words after it.
 */
void SetFontAtlasGlyphTable(FontAtlasContext *atlas, GlyphTableEntry *glyphTable, u16 *sjisGlyphs, u16 *sjisExtGlyphs) {
    atlas->glyphTable.cells = glyphTable;
    atlas->sjisGlyphs = sjisGlyphs;
    atlas->sjisExtGlyphs = sjisExtGlyphs;
}

/**
 * @note Address: 0x80137C70
 * @note Size: 0x10C
 * @note Match: 100%
 *
 * Loads a font atlas's texture into the texture cache, binds it as a
 * one-item draw list, and recomputes the atlas's cell UV scales. Returns
 * whether the texture fit in the cache.
 */
BOOL ResetFontAtlas(FontAtlasContext *atlas) {
    RenderState *renderState = &g_renderState;
    DrawItemListDesc desc;

    memset(&desc, 0, sizeof(DrawItemListDesc));
    desc.flags |= DRAW_ITEM_LIST_FLAG_ALPHA_SOURCE | DRAW_ITEM_LIST_FLAG_UNUSED_40 | DRAW_ITEM_LIST_FLAG_ALPHA_TEST | DRAW_ITEM_LIST_FLAG_BLEND | DRAW_ITEM_LIST_FLAG_UNUSED_02;
    desc.defaultChanColor.packed = 0xFFFFFFFF;

    atlas->fontTexIndex = AddTexObjCacheEntry(renderState->texObjCache, atlas->image + 1, atlas->image);

    desc.itemCount = 1;
    InitDrawItemRecord(&desc.item);
    desc.item.texIndex = atlas->fontTexIndex;
    desc.item.type = 3;
    desc.item.colorRemapPrev = 1;

    atlas->textureId = AppendTextureCacheEntryIndex(renderState->texBindingCache, &desc);

    if (!(atlas->sizingMode & FONT_SIZING_FIXED_CELL_WIDTH)) {
        atlas->atlasCellWidth = ((atlas->measureCellWidth << 14) / atlas->textureWidth);
    } else {
        atlas->atlasCellWidth = (0x4000 / atlas->textureWidth);
    }

    atlas->atlasRowHeight = ((atlas->measureCellHeight << 14) / atlas->textureHeight);
    atlas->atlasCellHeight = (0x4000 / atlas->textureHeight);

    return atlas->fontTexIndex >= 0;
}

/* Maps single-byte `code` to its glyph number through the glyph table,
 * or to glyph 0 when its character class is disabled in `mode`. */
static inline s32 LookupSingleByteGlyph(FontAtlasContext *atlas, u16 mode, s32 code) {
    if (code < 0x80) {
        if (code >= 0x30 && code <= 0x39) {
            if (!(mode & 1)) {
                return 0;
            }
        } else if (code >= 0x41 && code <= 0x5A) {
            if (!(mode & 2)) {
                return 0;
            }
        } else if (code >= 0x61 && code <= 0x7A) {
            if (!(mode & 4)) {
                return 0;
            }
        } else if (!(mode & 8)) {
            return 0;
        }
        code -= 0x20;
    } else if (code >= 0xA0 && code < 0xE0) {
        if (!(mode & 0x10)) {
            return 0;
        }
        code -= 0x40;
    }
    if (atlas->glyphTable.glyphNumbers != NULL) {
        code = atlas->glyphTable.glyphNumbers[code];
        if (code != 0) {
            code -= 0x100;
        }
    }
    return code;
}

/**
 * @note Address: 0x80137A50
 * @note Size: 0x220
 * @note Match: 100%
 *
 * Finds `code`'s glyph in `atlas` and writes the glyph cell's texel x/y to
 * `cell`. With sizing mode 0x80 the glyph table holds each printable
 * code's cell column/row directly. Otherwise codes map through u16 tables
 * of glyph numbers (0 = no glyph, else the glyph number plus 0x100):
 * Shift-JIS 0x8140-0x987F through `sjisGlyphs`, 0xE040-0xEAAF through
 * `sjisExtGlyphs`
 * (continuing the same numbering), and single-byte codes through the glyph
 * table, where mode bits 1/2/4/8/0x10 enable digits, capitals, lowercase,
 * other ASCII and half-width katakana; a disabled class draws glyph 0.
 */
void LookupGlyphCell(FontAtlasContext *atlas, s32 code, s16 *cell) {
    u16 mode = atlas->sizingMode;

    if (mode & 0x80) {
        if ((code >= 0x20 && code < 0x7F) || (code >= 0xA0 && code < 0xFF)) {
            if (atlas->glyphTable.cells != NULL) {
                GlyphTableEntry *entry = &atlas->glyphTable.cells[code - (code < 0x80 ? 0x20 : 0x40)];

                code = entry->u + entry->v * atlas->cellsPerRow;
            }
        } else {
            code = 0;
        }
    } else if (code >= 0x8140 && code < 0x9880) {
        if (!(mode & 0x20)) {
            code = 0;
        } else {
            code -= 0x8140;
            if (atlas->sjisGlyphs != NULL) {
                code = atlas->sjisGlyphs[code];
                if (code != 0) {
                    code -= 0x100;
                }
            }
        }
    } else if (code >= 0xE040 && code < 0xEAB0) {
        if (!(mode & 0x40)) {
            code = 0;
        } else {
            code -= 0xE040 - (0x9880 - 0x8140);
            if (atlas->sjisExtGlyphs != NULL) {
                code = atlas->sjisExtGlyphs[code];
                if (code != 0) {
                    code -= 0x100;
                }
            }
        }
    } else {
        code = LookupSingleByteGlyph(atlas, mode, code);
    }
    cell[0] = atlas->atlasCellWidth * (code % atlas->cellsPerRow);
    cell[1] = atlas->atlasRowHeight * (code / atlas->cellsPerRow);
}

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
        outParams->atlasRowHeight = atlas->atlasRowHeight;
    }

    count = 0;

    while ((c = (u8) *text++) != 0) {
        if ((c >= 0x20 && c < 0x7F) || (c >= 0xA0 && c < 0xFF)) {
            if (atlas->glyphTable.cells != NULL) {
                s32 base = (c < 0x80) ? 0x20 : 0x40;
                GlyphTableEntry *entry = atlas->glyphTable.cells + (c - base);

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
 * Returns the width in pixels, or 0 if there is no active font atlas.
 * DrawPicwickFrogsTab, for one, uses it to place a bio string after a
 * name.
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
            table = atlas->glyphTable.cells;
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
        params->atlasRowHeight = atlas->atlasRowHeight;
    }

    count = width = 0;

    while ((c = (u8) *text++) != 0) {
        if ((c >= 0x20 && c < 0x7F) || (c >= 0xA0 && c < 0xFF)) {
            if (atlas->glyphTable.cells != NULL) {
                s32 base = (c < 0x80) ? 0x20 : 0x40;
                GlyphTableEntry *entry = atlas->glyphTable.cells + (c - base);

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
        if (atlas->glyphTable.cells != NULL) {
            base = (charCode < 0x80) ? 0x20 : 0x40;
            return atlas->glyphTable.cells + (charCode - base);
        }
    }
    return NULL;
}
