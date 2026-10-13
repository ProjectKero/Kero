#include <dolphin/types.h>
#include "game/LayoutGlyphCells.h"
#include "game/Message.h"
#include "game/RenderPipeline.h"
#include "game/LookupGlyphCell.h"

/* Glyph atlas cells are stored in 0-16384 fixed point; a cell's u and v are
 * that divided by 16384. */
#define ATLAS_UNIT (1.0f / 16384.0f)

/**
 * @note Address: 0x80063C18
 * @note Size: 0xF4
 *
 * Lays `text` out left to right from (`x`, `y`), 0x12 pixels per
 * character, filling one GlyphCell per character and returning how many.
 * Line breaks are skipped, bytes from 0x80 up start a two-byte character,
 * and any other control character ends the text.
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 2 (rawdiff)
 */
s32 LayoutGlyphCells(GlyphCell *cells, char *text, s32 x, s32 y) {
    s32 count = 0;
    void *atlas = GetFontAtlas(0);

    for (;;) {
        s32 code = (u8) *text++;
        s16 cell[2];

        if (code == '\r' || code == '\n') {
            continue;
        }
        if (code < 0x20) {
            break;
        }
        if (code >= 0x80) {
            code = (code << 8) + (u8) *text++;
        }
        cells->x = x;
        cells->y = y;
        LookupGlyphCell(atlas, code, cell);
        x += 0x12;
        count++;
        cells->u = ATLAS_UNIT * cell[0];
        cells->v = ATLAS_UNIT * cell[1];
        cells++;
    }
    return count;
}

/**
 * @note Address: 0x80063B10
 * @note Size: 0x108
 *
 * LayoutGlyphCells for multi-line text: a line feed starts a new line
 * `lineHeight` below at the starting x, and a carriage return is skipped.
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 2 (rawdiff)
 */
s32 LayoutGlyphCellsLfLines(GlyphCell *cells, char *text, s32 x, s32 y, s32 lineHeight) {
    s32 count = 0;
    s32 startX = x;
    void *atlas = GetFontAtlas(0);

    for (;;) {
        s32 code = (u8) *text++;
        s16 cell[2];

        if (code == '\r') {
            continue;
        }
        if (code == '\n') {
            x = startX;
            y += lineHeight;
            continue;
        }
        if (code < 0x20) {
            break;
        }
        if (code >= 0x80) {
            code = (code << 8) + (u8) *text++;
        }
        cells->x = x;
        cells->y = y;
        LookupGlyphCell(atlas, code, cell);
        x += 0x12;
        count++;
        cells->u = ATLAS_UNIT * cell[0];
        cells->v = ATLAS_UNIT * cell[1];
        cells++;
    }
    return count;
}

/**
 * @note Address: 0x80063A08
 * @note Size: 0x108
 *
 * LayoutGlyphCells for multi-line text: a carriage return starts a new line
 * `lineHeight` below at the starting x, and a line feed is skipped.
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 2 (rawdiff)
 */
s32 LayoutGlyphCellsCrLines(GlyphCell *cells, char *text, s32 x, s32 y, s32 lineHeight) {
    s32 count = 0;
    s32 startX = x;
    void *atlas = GetFontAtlas(0);

    for (;;) {
        s32 code = (u8) *text++;
        s16 cell[2];

        if (code == '\n') {
            continue;
        }
        if (code == '\r') {
            x = startX;
            y += lineHeight;
            continue;
        }
        if (code < 0x20) {
            break;
        }
        if (code >= 0x80) {
            code = (code << 8) + (u8) *text++;
        }
        cells->x = x;
        cells->y = y;
        LookupGlyphCell(atlas, code, cell);
        x += 0x12;
        count++;
        cells->u = ATLAS_UNIT * cell[0];
        cells->v = ATLAS_UNIT * cell[1];
        cells++;
    }
    return count;
}
