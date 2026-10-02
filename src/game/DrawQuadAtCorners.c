#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawQuadAtCorners.h"

/**
 * @note Address: 0x800A4DDC
 * @note Size: 0xFC
 * @note Match: 100% (fuzzy)
 *
 * Draws a quad with four arbitrary corner points and `uvRect`'s texture
 * coordinates, DrawQuadAtPoints with a float depth (truncated to s16).
 * Its one caller (game/Shop.c) passes the corners of a rotated background
 * quad.
 */
void DrawQuadAtPointsF(TexturedRect *uvRect, s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3, f32 depth) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(x0, y0, (s16) depth);
    GXTexCoord2s16(uvRect->u0, uvRect->v0);

    GXPosition3s16(x1, y1, (s16) depth);
    GXTexCoord2s16(uvRect->u1, uvRect->v0);

    GXPosition3s16(x3, y3, (s16) depth);
    GXTexCoord2s16(uvRect->u1, uvRect->v1);

    GXPosition3s16(x2, y2, (s16) depth);
    GXTexCoord2s16(uvRect->u0, uvRect->v1);
    GXEnd();
}

/**
 * @note Address: 0x800A4ED8
 * @note Size: 0xD0
 * @note Match: 100% (fuzzy)
 *
 * Draws a quad with four arbitrary corner points and `uvRect`'s texture
 * coordinates. The vertices go out as (x0, y0), (x1, y1), (x3, y3),
 * (x2, y2) with texture corners (u0, v0), (u1, v0), (u1, v1), (u0, v1), so
 * callers list the corners column by column.
 */
void DrawQuadAtPoints(TexturedRect *uvRect, s16 depth, s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(x0, y0, depth);
    GXTexCoord2s16(uvRect->u0, uvRect->v0);

    GXPosition3s16(x1, y1, depth);
    GXTexCoord2s16(uvRect->u1, uvRect->v0);

    GXPosition3s16(x3, y3, depth);
    GXTexCoord2s16(uvRect->u1, uvRect->v1);

    GXPosition3s16(x2, y2, depth);
    GXTexCoord2s16(uvRect->u0, uvRect->v1);
    GXEnd();
}

/**
 * @note Address: 0x800A4FA8
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * Draws an explicit screen-space box (x0, y0)-(x1, y1) using `uvRect`'s
 * texture coordinates only: a stack copy of `uvRect` gets its position
 * replaced by the 4 corner arguments. Its callers (game/DrawShopGlowPanelsAndReadouts.c)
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
