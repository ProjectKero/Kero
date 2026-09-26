#include <dolphin/types.h>
#include "game/LayoutGlyphCells.h"
#include "game/Message.h"

/* Looks up `code`'s cell in `atlas`, writing its texel x/y to `cell`. */
void fn_80137A50(void *atlas, s32 code, s16 *cell);

extern const f32 lbl_8029DCC0; /* texels to texture coordinates */

/**
 * @note Address: 0x80063C18
 * @note Size: 0xF4
 *
 * Lays `text` out left to right from (`x`, `y`), 0x12 pixels per
 * character, filling one GlyphCell per character and returning how many.
 * Line breaks are skipped, bytes from 0x80 up start a two-byte character,
 * and any other control character ends the text.
 */
s32 LayoutGlyphCells(GlyphCell *cells, u8 *text, s16 x, s16 y) {
    s32 count = 0;
    void *atlas = GetFontAtlas(0);

    for (;;) {
        s32 code = *text++;
        s16 cell[2];

        if (code == '\r' || code == '\n') {
            continue;
        }
        if (code < 0x20) {
            break;
        }
        if (code >= 0x80) {
            code = (code << 8) + *text++;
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
