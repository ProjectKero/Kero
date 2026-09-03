#include <dolphin/types.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/DrawQuad.h"

/* Real vertex layout, confirmed via full disasm of both functions (the
 * first draft of this file guessed a "4 independent corners" rect and was
 * wrong - re-derived from the raw FIFO write order, which only makes sense
 * as a standard 2-corner screen rect PLUS a 2-corner UV rect): a textured,
 * screen-space quad, drawn in the standard TL/TR/BR/BL vertex order with
 * POS3s16(x,y,depth) + TEXCOORD2s16(u,v) per vertex (DrawColoredQuad
 * additionally emits COLOR4u8 between them). Extremely widely reused:
 * DrawQuad has ~119 call sites project-wide, DrawColoredQuad ~34 - these
 * are the game's fundamental 2D UI-rendering primitives (buttons,
 * backgrounds, highlight boxes, etc), found while tracing the confirmed
 * DrawText/LayoutTextLine glyph renderer back to its own quad-drawing
 * primitive. */
typedef struct TexturedRect {
    s16 x0, y0, x1, y1;
    s16 u0, v0, u1, v1;
} TexturedRect;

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
}

/* Same as DrawColoredQuad but with no color output at all - relies on the
 * caller's already-set channel/material color. */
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
}
