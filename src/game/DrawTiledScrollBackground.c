#include <dolphin/types.h>
#include "game/DrawQuad.h"

/**
 * @note Address: 0x80099CA0
 * @note Size: 0xB4
 * @note Match: 100%
 *
 * Draws a scrolling tiled grid of quads covering the full 640x480
 * screen: `uv`'s texture coords are shared by every tile (only
 * x0/y0/x1/y1 vary per tile), each tile is `tileW`x`tileH` screen
 * pixels, and `span` is a scroll-phase value - the grid's starting
 * X/Y are `span % tileW`/`-(span % tileH)`, so incrementing `span`
 * over time scrolls the whole pattern smoothly without repositioning
 * individual tiles. The inner loop starts an extra fixed 0x80 (128px)
 * further left than the phase alone requires, guaranteeing the
 * leftmost column starts off-screen so no gap shows at the left edge.
 * The `tileW++; tileW--;` pair and the `& 0xFFFFFFFFu` mask on `y1`
 * are semantically inert but required to reproduce retail's exact
 * register allocation - do not remove them as dead code.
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
