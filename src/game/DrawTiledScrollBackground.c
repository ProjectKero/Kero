#include <dolphin/types.h>
#include "game/DrawQuad.h"

/**
 * @note Address: 0x80099CA0
 * @note Size: 0xB4
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_80099C50_text.s).
 * Draws a scrolling tiled grid of quads covering the full 640x480 screen:
 * `uv`'s u0/v0/u1/v1 texture coords are shared by every tile (copied once
 * to a local rect, only x0/y0/x1/y1 get overwritten per tile), each tile
 * is `tileW`x`tileH` screen pixels, and `span` is a scroll-phase value -
 * the grid's starting X/Y are `span % tileW`/`-(span % tileH)` (the classic
 * div/mul/subf remainder idiom, confirmed by the real disasm using no
 * native modulo instruction), so incrementing `span` over time by the
 * caller scrolls the whole tiled pattern smoothly without repositioning
 * individual tiles. The inner loop's X start is offset an extra fixed
 * 0x80 (128px) further left than the phase alone requires, a margin
 * guaranteeing the leftmost column starts off-screen so the tiling never
 * shows a gap at the left edge regardless of tile size.
 *
 * TRUE 100% (2026-09-06). A prior session's 10000+-iteration permuter
 * run plateaued at 99.56% and called the remaining 4-word gap a genuine
 * register-allocator plateau - a false negative from an insufficiently
 * long run, per this project's standing "don't trust a short run's
 * silence" rule. A fresh ~11.5k-iteration run found the real fix:
 * declaring `x0` after `x`/`y` (not before), an inert `tileW++; tileW--;`
 * pair before the inner loop, and an inert `& 0xFFFFFFFFu` mask on the
 * `y1` truncation - all 3 are semantically no-ops but perturb MWCC's
 * register allocation into retail's exact form.
 */
void MaybeDrawTiledScrollBackground(TexturedRect *uv, s16 depth, s32 span, s32 tileW, s32 tileH) {
    TexturedRect rect = *uv;
    s32 y0 = -(span % tileH);
    s32 x;
    s32 y;
    s32 x0 = span % tileW;

    for (y = y0; y < 0x1E0; y += tileH) {
        s32 y1 = y + tileH;

        tileW++;
        tileW--;
        for (x = x0 - 0x80; x < 0x280; x += tileW) {
            rect.x0 = (s16) x;
            rect.y0 = (s16) y;
            rect.x1 = (s16) (x + tileW);
            rect.y1 = (s16) (y1 & 0xFFFFFFFFu);
            DrawQuad(&rect, depth);
        }
    }
}
