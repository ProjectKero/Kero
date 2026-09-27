#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawQuad.h"
#include "game/DrawOffsetQuad.h"

/**
 * @note Address: 0x800A5300
 * @note Size: 0x150
 * @note Match: 100% (fuzzy)
 *
 * DrawColoredQuad with the rect's position shifted by (dx, dy); u/v are
 * untouched. Works on a stack copy of the rect. No caller found yet.
 * `color` is a packed 0xRRGGBBAA word, read back byte by byte from its
 * stack slot. The color locals are declared alpha-first: declared red-first,
 * MWCC hands out the saved registers in the opposite order from retail.
 */
void DrawColoredQuadOffset(TexturedRect *rect, s16 depth, u32 color, s32 dx, s32 dy) {
    TexturedRect r = *rect;
    u8 *rgba = (u8 *) &color;
    u8 alpha, blue, green, red;

    red = rgba[0];
    green = rgba[1];
    blue = rgba[2];
    alpha = rgba[3];

    r.x0 += dx;
    r.x1 += dx;
    r.y0 += dy;
    r.y1 += dy;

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

/**
 * @note Address: 0x800A5450
 * @note Size: 0x114
 * @note Match: 100% (fuzzy)
 *
 * DrawQuad with the position shifted by (dx, dy) and u shifted by du; v is
 * untouched. Works on a stack copy of the rect. No caller found yet.
 */
void DrawQuadOffsetXYU(TexturedRect *rect, s16 depth, s32 dx, s32 dy, s32 du) {
    TexturedRect r = *rect;

    r.x0 += dx;
    r.x1 += dx;
    r.y0 += dy;
    r.y1 += dy;
    r.u0 += du;
    r.u1 += du;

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

/**
 * @note Address: 0x800A5564
 * @note Size: 0xFC
 * @note Match: 100% (fuzzy)
 *
 * DrawQuad with the position shifted by (dx, dy); u/v are untouched. Works
 * on a stack copy of the rect. Called from game/SoundOptionsMenuDraw.c's
 * controller-icon decoration loop.
 */
void DrawQuadOffsetXY(TexturedRect *rect, s16 depth, s32 dx, s32 dy) {
    TexturedRect r = *rect;

    r.x0 += dx;
    r.x1 += dx;
    r.y0 += dy;
    r.y1 += dy;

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

/**
 * @note Address: 0x800A5660
 * @note Size: 0xE4
 * @note Match: 100% (fuzzy)
 *
 * DrawQuad with y0/y1 shifted by dy; x/u/v are untouched. Works on a stack
 * copy of the rect. Called from game/FrontEnd.c's main-menu icon row and
 * game/SoundOptionsMenuDraw.c's row-highlight box.
 */
void DrawQuadOffsetY(TexturedRect *rect, s16 depth, s32 dy) {
    TexturedRect r = *rect;

    r.y0 += dy;
    r.y1 += dy;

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

/**
 * @note Address: 0x800A5744
 * @note Size: 0xFC
 * @note Match: 100% (fuzzy)
 *
 * DrawQuad with x0/x1 shifted by dx and u0/u1 shifted by du; y/v are
 * untouched. Works on a stack copy of the rect. No caller found yet.
 */
void DrawQuadOffsetXU(TexturedRect *rect, s16 depth, s32 dx, s32 du) {
    TexturedRect r = *rect;

    r.x0 += dx;
    r.x1 += dx;
    r.u0 += du;
    r.u1 += du;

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

/**
 * @note Address: 0x800A5840
 * @note Size: 0xE4
 * @note Match: 100% (fuzzy)
 *
 * DrawQuad with x0/x1 shifted by dx; y/u/v are untouched. Works on a stack
 * copy of the rect.
 */
void DrawQuadOffsetX(TexturedRect *rect, s16 depth, s32 dx) {
    TexturedRect r = *rect;

    r.x0 += dx;
    r.x1 += dx;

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

/* Real vertex layout: a textured, screen-space quad, drawn in the
 * standard TL/TR/BR/BL vertex order with POS3s16(x,y,depth) +
 * TEXCOORD2s16(u,v) per vertex (DrawColoredQuad additionally emits
 * COLOR4u8 between them). Extremely widely reused: DrawQuad has ~119
 * call sites project-wide, DrawColoredQuad ~34 - these are the game's
 * fundamental 2D UI-rendering primitives (buttons, backgrounds,
 * highlight boxes, etc). */
/**
 * @note Address: 0x800A5924
 * @note Size: 0x124
 * @note Match: 100% (fuzzy)
 *
 * Draws `rect` as one textured, colored quad (TL/TR/BR/BL, POS3s16 +
 * COLOR4u8 + TEXCOORD2s16 per vertex) at `depth`. `color` is a packed
 * 0xRRGGBBAA word, read back byte by byte from its stack slot.
 */
void DrawColoredQuad(TexturedRect *rect, s16 depth, u32 color) {
    u8 *c = (u8 *) &color;
    u8 r = c[0];
    u8 g = c[1];
    u8 b = c[2];
    u8 a = c[3];

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(rect->x0, rect->y0, depth);
    GXColor4u8(r, g, b, a);
    GXTexCoord2s16(rect->u0, rect->v0);

    GXPosition3s16(rect->x1, rect->y0, depth);
    GXColor4u8(r, g, b, a);
    GXTexCoord2s16(rect->u1, rect->v0);

    GXPosition3s16(rect->x1, rect->y1, depth);
    GXColor4u8(r, g, b, a);
    GXTexCoord2s16(rect->u1, rect->v1);

    GXPosition3s16(rect->x0, rect->y1, depth);
    GXColor4u8(r, g, b, a);
    GXTexCoord2s16(rect->u0, rect->v1);
    GXEnd();
}

/**
 * @note Address: 0x800A5A48
 * @note Size: 0xD8
 * @note Match: 100% (fuzzy)
 *
 * Same as DrawColoredQuad but with no color output; relies on the
 * caller's channel/material color.
 */
void DrawQuad(TexturedRect *rect, s16 depth) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(rect->x0, rect->y0, depth);
    GXTexCoord2s16(rect->u0, rect->v0);

    GXPosition3s16(rect->x1, rect->y0, depth);
    GXTexCoord2s16(rect->u1, rect->v0);

    GXPosition3s16(rect->x1, rect->y1, depth);
    GXTexCoord2s16(rect->u1, rect->v1);

    GXPosition3s16(rect->x0, rect->y1, depth);
    GXTexCoord2s16(rect->u0, rect->v1);
    GXEnd();
}
