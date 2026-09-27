#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawQuadAtCorners.h"

/**
 * @note Address: 0x800A4FA8
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * Draws an explicit screen-space box (x0, y0)-(x1, y1) using `uvRect`'s
 * texture coordinates only: a stack copy of `uvRect` gets its position
 * replaced by the 4 corner arguments. Its callers (game/fn_80065680.c)
 * pass 4 literal corners and `depth` 1.
 */
void DrawQuadAtCorners(TexturedRect *uvRect, s16 depth, s32 x0, s32 y0, s32 x1, s32 y1) {
    TexturedRect r = *uvRect;

    r.x0 = (s16) x0;
    r.x1 = (s16) x1;
    r.y0 = (s16) y0;
    r.y1 = (s16) y1;

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(r.x0, r.y0, depth);
    GXTexCoord2s16(r.u0, r.v0);

    GXPosition3s16(r.x1, r.y0, depth);
    GXTexCoord2s16(r.u1, r.v0);

    GXPosition3s16(r.x1, r.y1, depth);
    GXTexCoord2s16(r.u1, r.v1);

    GXPosition3s16(r.x0, r.y1, depth);
    GXTexCoord2s16(r.u0, r.v1);
    GXEnd();
}
