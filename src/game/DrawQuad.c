#include <dolphin/types.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/DrawQuad.h"

/* Real vertex layout: a textured, screen-space quad, drawn in the
 * standard TL/TR/BR/BL vertex order with POS3s16(x,y,depth) +
 * TEXCOORD2s16(u,v) per vertex (DrawColoredQuad additionally emits
 * COLOR4u8 between them). Extremely widely reused: DrawQuad has ~119
 * call sites project-wide, DrawColoredQuad ~34 - these are the game's
 * fundamental 2D UI-rendering primitives (buttons, backgrounds,
 * highlight boxes, etc). */
/**
 * @note Match: 100%
 *
 * Real signature: the color arrives as a single packed 0xRRGGBBAA u32,
 * not 4 separate u8 params (spilled to the stack and decomposed via a
 * `u8*` alias, matching game/DrawOffsetQuad.c's DrawColoredQuadOffset
 * convention). The last vertex's `(unsigned long)` cast on `rect->v1`
 * is semantically inert (v1 truncates to the same bits either way) but
 * is required to reproduce retail's exact register scheduling - do not
 * remove it as dead code.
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
    GXTexCoord2s16(rect->u0, (unsigned long) rect->v1);
    GXEnd();
}

/**
 * @note Match: 100%
 *
 * Same as DrawColoredQuad but with no color output - relies on the
 * caller's already-set channel/material color. The last vertex's
 * `& 0xFFFFu` mask on `rect->y1` is semantically inert (y1 is already
 * s16, truncated to the same bits either way) but is required to
 * reproduce retail's exact register scheduling - do not remove it as
 * dead code.
 */
void DrawQuad(TexturedRect *rect, s16 depth) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(rect->x0, rect->y0, depth);
    GXTexCoord2s16(rect->u0, rect->v0);

    GXPosition3s16(rect->x1, rect->y0, depth);
    GXTexCoord2s16(rect->u1, rect->v0);

    GXPosition3s16(rect->x1, rect->y1, depth);
    GXTexCoord2s16(rect->u1, rect->v1);

    GXPosition3s16(rect->x0, rect->y1 & 0xFFFFu, depth);
    GXTexCoord2s16(rect->u0, rect->v1);
    GXEnd();
}
