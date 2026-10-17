#include <dolphin/types.h>

#include "game/DrawColoredQuadAtCorners.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXVert.h"
#include "game/DrawQuad.h"

/**
 * @note Address: 0x800A4CAC
 * @note Size: 0x130
 * @note Match: 100%
 *
 * The colored counterpart of DrawQuadAtCorners's DrawQuadAtCorners:
 * draws an explicit screen-space box with `uvRect`'s texture coordinates
 * and a packed 0xRRGGBBAA `color`, read back byte by byte from its stack
 * slot. Its callers (DrawShopGlowPanelsAndReadouts) pass a color built from a
 * per-item highlight-glow byte, 4 literal corners and `depth` 1. The color
 * locals are declared alpha-first: declared red-first, MWCC hands out the
 * saved registers in the opposite order from retail.
 */
void DrawColoredQuadAtCorners(TexturedRect *uvRect, s16 depth, u32 color, s32 x0, s32 y0, s32 x1, s32 y1) {
    TexturedRect r = *uvRect;
    u8 *colorBytes = (u8 *) &color;
    u8 alpha, blue, green, red;

    red = colorBytes[0];
    green = colorBytes[1];
    blue = colorBytes[2];
    alpha = colorBytes[3];

    r.x0 = x0;
    r.x1 = x1;
    r.y0 = y0;
    r.y1 = y1;

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(r.x0, r.y0, depth);
    GXColor4u8(red, green, blue, alpha);
    GXTexCoord2s16(r.u0, r.v0);

    GXPosition3s16(r.x1, r.y0, depth);
    GXColor4u8(red, green, blue, alpha);
    GXTexCoord2s16(r.u1, r.v0);

    GXPosition3s16(r.x1, r.y1, depth);
    GXColor4u8(red, green, blue, alpha);
    GXTexCoord2s16(r.u1, r.v1);

    GXPosition3s16(r.x0, r.y1, depth);
    GXColor4u8(red, green, blue, alpha);
    GXTexCoord2s16(r.u0, r.v1);
    GXEnd();
}
