#include <dolphin/types.h>
#include "game/DrawMultilineTextWithIndent.h"
#include "game/DrawMultilineText.h"
#include "game/ComputeTextLineWidth.h"
#include "game/Message.h"


/**
 * @note Address: 0x800A5F44
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Draws `text` at (`x`, `y`), starting every following line back at `x`.
 * See DrawMultilineTextWithIndent for the line-break rules.
 */
void DrawMultilineText(s32 x, s32 y, s32 size, s32 lineHeight, s32 breakFlags, const char *text, u32 color) {
    DrawMultilineTextWithIndent(x, y, size, lineHeight, breakFlags, text, color, x);
}

/**
 * @note Address: 0x800A5F68
 * @note Size: 0x140
 * @note Match: 96.06% (fuzzy)
 *
 * Draws `text` starting at (`x`, `y` - 4), one DrawTextLine call per
 * segment between line-break characters. Each `\n` (when `breakFlags`
 * bit 0 is set) or `\r` (bit 1) moves down by `lineHeight` and restarts
 * at `lineStartX`; a break character whose bit is clear only ends the
 * segment, and the next one continues right after it. Segments are
 * nul-terminated in place while they're measured and drawn, then the
 * break character is put back.
 */
void DrawMultilineTextWithIndent(s32 x, s32 y, s32 size, s32 lineHeight, s32 breakFlags, const char *text, u32 color, s32 lineStartX) {
    s32 drawX = x;
    char *line = (char *) text;
    char *p = (char *) text;

    y -= 4;
    for (; *p != 0; p++) {
        switch (*p) {
        case '\n':
            *p = 0;
            x += ComputeTextLineWidth(line);
            DrawTextLine(drawX, y, size, line, color);
            *p = '\n';
            if (breakFlags & 1) {
                y += lineHeight;
                x = lineStartX;
            }
            drawX = x;
            line = p + 1;
            break;
        case '\r':
            *p = 0;
            x += ComputeTextLineWidth(line);
            DrawTextLine(drawX, y, size, line, color);
            *p = '\r';
            if (breakFlags & 2) {
                y += lineHeight;
                x = lineStartX;
            }
            drawX = x;
            line = p + 1;
            break;
        }
    }
    if (*line != 0) {
        DrawTextLine(drawX, y, size, line, color);
    }
}
