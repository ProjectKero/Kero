#include <dolphin/types.h>
#include "game/DrawQuad.h"

typedef struct TexturedRect {
    s16 x0, y0, x1, y1;
    s16 u0, v0, u1, v1;
} TexturedRect;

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
 * shows a gap at the left edge regardless of tile size. 99.56%
 * (permuter-assisted: declaring the `x`/`y` loop variables as 2 separate
 * statements, in `x` `y` order, instead of one combined `s32 y, x;`
 * closed a real 98.2%->99.56% gap - genuinely just declaration-order
 * register-preference, not a logic difference, verified in the real
 * build). The remaining 4-word residual is a register swap between the
 * `x0` local (computed once outside the loops) and the inner `y1` local
 * (recomputed each outer iteration) - retail keeps x0 in r28/y1 in r31,
 * this compile has them flipped. Confirmed not closable by further
 * source-level reordering: tried swapping x0/y0 declaration order,
 * hoisting `y1` to function scope (before AND after x0/y0), and a fresh
 * decomp-permuter run (tools/permuter_work) for 10000+ iterations,
 * best score never left the baseline - genuine register-allocator
 * plateau, not chased further.
 */
void MaybeDrawTiledScrollBackground(TexturedRect *uv, s16 depth, s32 span, s32 tileW, s32 tileH) {
    TexturedRect rect = *uv;
    s32 y0 = -(span % tileH);
    s32 x0 = span % tileW;
    s32 x;
    s32 y;

    for (y = y0; y < 0x1E0; y += tileH) {
        s32 y1 = y + tileH;

        for (x = x0 - 0x80; x < 0x280; x += tileW) {
            rect.x0 = (s16) x;
            rect.y0 = (s16) y;
            rect.x1 = (s16) (x + tileW);
            rect.y1 = (s16) y1;
            DrawQuad(&rect, depth);
        }
    }
}
