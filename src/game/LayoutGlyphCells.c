#include <dolphin/types.h>
#include "game/LayoutGlyphCells.h"
#include "game/Message.h"

/* Looks up `code`'s cell in `atlas`, writing its texel x/y to `cell`. */
void fn_80137A50(void *atlas, s32 code, s16 *cell);

extern const f32 lbl_8029DCC0; /* texels to texture coordinates */

/**
 * @note Address: 0x80063A08
 * @note Size: 0x108
 *
 * LayoutGlyphCells for multi-line text: a carriage return starts a new line
 * `lineHeight` below at the starting x, and a line feed is skipped.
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
        fn_80137A50(atlas, code, cell);
        x += 0x12;
        count++;
        cells->u = lbl_8029DCC0 * cell[0];
        cells->v = lbl_8029DCC0 * cell[1];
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
        fn_80137A50(atlas, code, cell);
        x += 0x12;
        count++;
        cells->u = lbl_8029DCC0 * cell[0];
        cells->v = lbl_8029DCC0 * cell[1];
        cells++;
    }
    return count;
}

/**
 * @note Address: 0x80063C18
 * @note Size: 0xF4
 *
 * Lays `text` out left to right from (`x`, `y`), 0x12 pixels per
 * character, filling one GlyphCell per character and returning how many.
 * Line breaks are skipped, bytes from 0x80 up start a two-byte character,
 * and any other control character ends the text.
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
        fn_80137A50(atlas, code, cell);
        x += 0x12;
        count++;
        cells->u = lbl_8029DCC0 * cell[0];
        cells->v = lbl_8029DCC0 * cell[1];
        cells++;
    }
    return count;
}
