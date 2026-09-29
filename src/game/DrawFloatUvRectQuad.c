#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawFloatUvRectQuad.h"

/**
 * @note Address: 0x800A5B20
 * @note Size: 0x114
 * @note Match: 100% (fuzzy)
 *
 * DrawFloatUvRectQuad with the corners shifted by (dx, dy); u/v are
 * untouched. Works on a stack copy of the rect.
 */
void DrawFloatUvRectQuadOffsetXY(FloatUvRect *rect, f32 depth, f32 dx, f32 dy) {
    FloatUvRect r = *rect;

    r.x0 += dx;
    r.x1 += dx;
    r.y0 += dy;
    r.y1 += dy;

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(r.x0, r.y0, depth);
    GXTexCoord2s16(r.uv.corners.u0, r.uv.corners.v0);
    GXPosition3f32(r.x1, r.y0, depth);
    GXTexCoord2s16(r.uv.corners.u1, r.uv.corners.v0);
    GXPosition3f32(r.x1, r.y1, depth);
    GXTexCoord2s16(r.uv.corners.u1, r.uv.corners.v1);
    GXPosition3f32(r.x0, r.y1, depth);
    GXTexCoord2s16(r.uv.corners.u0, r.uv.corners.v1);
    GXEnd();
}

/**
 * @note Address: 0x800A5C34
 * @note Size: 0xFC
 * @note Match: 100% (fuzzy)
 *
 * DrawFloatUvRectQuad with the corners shifted by dx along x only.
 */
void DrawFloatUvRectQuadOffsetX(FloatUvRect *rect, f32 depth, f32 dx) {
    FloatUvRect r = *rect;

    r.x0 += dx;
    r.x1 += dx;

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(r.x0, r.y0, depth);
    GXTexCoord2s16(r.uv.corners.u0, r.uv.corners.v0);
    GXPosition3f32(r.x1, r.y0, depth);
    GXTexCoord2s16(r.uv.corners.u1, r.uv.corners.v0);
    GXPosition3f32(r.x1, r.y1, depth);
    GXTexCoord2s16(r.uv.corners.u1, r.uv.corners.v1);
    GXPosition3f32(r.x0, r.y1, depth);
    GXTexCoord2s16(r.uv.corners.u0, r.uv.corners.v1);
    GXEnd();
}

/**
 * @note Address: 0x800A5D30
 * @note Size: 0x134
 * @note Match: 100% (fuzzy)
 *
 * DrawFloatUvRectQuad with a per-vertex color (`color` is RGBA).
 */
void DrawColoredFloatUvRectQuad(FloatUvRect *rect, u32 color, f32 depth) {
    u8 *c = (u8 *) &color;
    u8 r = c[0];
    u8 g = c[1];
    u8 b = c[2];
    u8 a = c[3];

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(rect->x0, rect->y0, depth);
    GXColor4u8(r, g, b, a);
    GXTexCoord2s16(rect->uv.corners.u0, rect->uv.corners.v0);
    GXPosition3f32(rect->x1, rect->y0, depth);
    GXColor4u8(r, g, b, a);
    GXTexCoord2s16(rect->uv.corners.u1, rect->uv.corners.v0);
    GXPosition3f32(rect->x1, rect->y1, depth);
    GXColor4u8(r, g, b, a);
    GXTexCoord2s16(rect->uv.corners.u1, rect->uv.corners.v1);
    GXPosition3f32(rect->x0, rect->y1, depth);
    GXColor4u8(r, g, b, a);
    GXTexCoord2s16(rect->uv.corners.u0, rect->uv.corners.v1);
    GXEnd();
}

/**
 * @note Address: 0x800A5E64
 * @note Size: 0xE0
 * @note Match: 100% (fuzzy)
 *
 * The widget/UI system's core screen-space quad primitive (~44 call
 * sites): draws `rect` as one GX_QUADS quad, TL/TR/BR/BL, with
 * POS3f32(x, y, depth) + TEXCOORD2s16(u, v) per vertex. The caller sets up
 * the GX_VTXFMT0 vertex descriptor. Call sites whose trailing 8 bytes have
 * a different producer shape (HubRect's 2 f32s, the widget u32[6] copies,
 * byte-indexed table bases) cast explicitly; the union in the header is
 * what makes those shapes legal.
 */
void DrawFloatUvRectQuad(FloatUvRect *rect, f32 depth) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(rect->x0, rect->y0, depth);
    GXTexCoord2s16(rect->uv.corners.u0, rect->uv.corners.v0);
    GXPosition3f32(rect->x1, rect->y0, depth);
    GXTexCoord2s16(rect->uv.corners.u1, rect->uv.corners.v0);
    GXPosition3f32(rect->x1, rect->y1, depth);
    GXTexCoord2s16(rect->uv.corners.u1, rect->uv.corners.v1);
    GXPosition3f32(rect->x0, rect->y1, depth);
    GXTexCoord2s16(rect->uv.corners.u0, rect->uv.corners.v1);
    GXEnd();
}
