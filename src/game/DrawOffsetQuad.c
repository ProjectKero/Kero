#include <dolphin/types.h>
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/DrawQuad.h"

/* Same TexturedRect layout as game/DrawQuad.c's own copy (x0,y0,x1,y1,
 * u0,v0,u1,v1, all s16) - redeclared locally per this project's established
 * convention (see game/DrawQuad.h's own top comment) rather than shared via
 * a real struct definition, since the real name/full field set isn't
 * confirmed. */
typedef struct TexturedRect {
    s16 x0, y0, x1, y1;
    s16 u0, v0, u1, v1;
} TexturedRect;

/**
 * @note Address: 0x800A5300
 * @note Size: 0x150
 *
 * First-time decompile (m2c + hand-disasm, no confirmed real caller found
 * project-wide yet). DrawColoredQuad's own vertex shape (POS3s16 +
 * COLOR4u8 + TEXCOORD2s16, same TL/TR/BR/BL winding as DrawQuad/
 * DrawColoredQuad) but with 2 differences confirmed via direct disasm: (1)
 * `color` arrives as one packed 0xRRGGBBAA u32 (matching this project's
 * other packed-color call sites, e.g. game/SoundOptionsMenuDraw.c's own
 * fn_800BBE74/MaybeDrawFullscreenGradientQuad calls) instead of 4 separate
 * u8 args - confirmed by the real code storing it to its own stack slot
 * and reading it back one byte at a time (`lbz`) in R/G/B/A order; (2) the
 * rect's own x0/x1 and y0/y1 are both shifted by (dx,dy) before being
 * drawn, u/v left untouched. Not yet raw_bytes_match-diffed.
 */
void DrawColoredQuadOffset(TexturedRect *rect, s16 depth, u32 color, s32 dx, s32 dy) {
    u8 r = (u8) (color >> 24);
    u8 g = (u8) (color >> 16);
    u8 b = (u8) (color >> 8);
    u8 a = (u8) color;

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(rect->x0 + dx, rect->y0 + dy, depth);
    GXColor4u8(r, g, b, a);
    GXTexCoord2s16(rect->u0, rect->v0);

    GXPosition3s16(rect->x1 + dx, rect->y0 + dy, depth);
    GXColor4u8(r, g, b, a);
    GXTexCoord2s16(rect->u1, rect->v0);

    GXPosition3s16(rect->x1 + dx, rect->y1 + dy, depth);
    GXColor4u8(r, g, b, a);
    GXTexCoord2s16(rect->u1, rect->v1);

    GXPosition3s16(rect->x0 + dx, rect->y1 + dy, depth);
    GXColor4u8(r, g, b, a);
    GXTexCoord2s16(rect->u0, rect->v1);
}

/**
 * @note Address: 0x800A5450
 * @note Size: 0x114
 *
 * First-time decompile (m2c + hand-disasm, no confirmed real caller found
 * project-wide yet). DrawQuad's own vertex shape (POS3s16 + TEXCOORD2s16,
 * no color) but with the position shifted by (dx,dy) AND the u texture
 * coordinate independently shifted by du - v is left untouched. Confirmed
 * via direct disasm: only u0/u1 (not v0/v1) get the 3rd offset added. Not
 * yet raw_bytes_match-diffed.
 */
void DrawQuadOffsetXYU(TexturedRect *rect, s16 depth, s32 dx, s32 dy, s32 du) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(rect->x0 + dx, rect->y0 + dy, depth);
    GXTexCoord2s16(rect->u0 + du, rect->v0);

    GXPosition3s16(rect->x1 + dx, rect->y0 + dy, depth);
    GXTexCoord2s16(rect->u1 + du, rect->v0);

    GXPosition3s16(rect->x1 + dx, rect->y1 + dy, depth);
    GXTexCoord2s16(rect->u1 + du, rect->v1);

    GXPosition3s16(rect->x0 + dx, rect->y1 + dy, depth);
    GXTexCoord2s16(rect->u0 + du, rect->v1);
}

/**
 * @note Address: 0x800A5564
 * @note Size: 0xFC
 *
 * DrawQuad's own vertex shape (POS3s16 + TEXCOORD2s16, no color), with
 * the whole rect's position shifted by (dx,dy) - u/v untouched. Real
 * 4-argument (rect, depth, dx, dy) shape confirmed both via direct disasm
 * and its one real call site (game/SoundOptionsMenuDraw.c's controller-
 * type icon-decoration loop, passing a real per-icon (x,y) position
 * table). Not yet raw_bytes_match-diffed.
 */
void DrawQuadOffsetXY(TexturedRect *rect, s16 depth, s32 dx, s32 dy) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(rect->x0 + dx, rect->y0 + dy, depth);
    GXTexCoord2s16(rect->u0, rect->v0);

    GXPosition3s16(rect->x1 + dx, rect->y0 + dy, depth);
    GXTexCoord2s16(rect->u1, rect->v0);

    GXPosition3s16(rect->x1 + dx, rect->y1 + dy, depth);
    GXTexCoord2s16(rect->u1, rect->v1);

    GXPosition3s16(rect->x0 + dx, rect->y1 + dy, depth);
    GXTexCoord2s16(rect->u0, rect->v1);
}

/**
 * @note Address: 0x800A5660
 * @note Size: 0xE4
 *
 * DrawQuad's own vertex shape (POS3s16 + TEXCOORD2s16, no color), with
 * only the rect's y0/y1 shifted by dy - x/u/v untouched. Real 3-argument
 * (rect, depth, dy) shape confirmed via direct disasm AND both of its
 * real callers (game/HubTransitionUpdate.c's main-menu icon row picker,
 * which was previously mis-declared as a 3rd "texOffsetY" argument - it's
 * really a Y POSITION offset, confirmed by disasm showing it added onto
 * y0/y1 alongside the position writes, nowhere near the u/v writes;
 * game/SoundOptionsMenuDraw.c's row-highlight-box loop, which was
 * previously mis-declared with a bogus, unused 4th "selectMask" argument -
 * the real function only ever reads 3 registers, confirmed by direct
 * disasm showing no 4th-argument register read anywhere in its body). Not
 * yet raw_bytes_match-diffed.
 */
void DrawQuadOffsetY(TexturedRect *rect, s16 depth, s32 dy) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(rect->x0, rect->y0 + dy, depth);
    GXTexCoord2s16(rect->u0, rect->v0);

    GXPosition3s16(rect->x1, rect->y0 + dy, depth);
    GXTexCoord2s16(rect->u1, rect->v0);

    GXPosition3s16(rect->x1, rect->y1 + dy, depth);
    GXTexCoord2s16(rect->u1, rect->v1);

    GXPosition3s16(rect->x0, rect->y1 + dy, depth);
    GXTexCoord2s16(rect->u0, rect->v1);
}

/**
 * @note Address: 0x800A5744
 * @note Size: 0xFC
 *
 * DrawQuad's own vertex shape (POS3s16 + TEXCOORD2s16, no color), with
 * x0/x1 shifted by dx AND u0/u1 independently shifted by du - y/v
 * untouched. Confirmed via direct disasm (mirrors DrawQuadOffsetXYU's
 * u-only-not-v pattern, but on the x/u axis instead of x,y/u). No
 * confirmed real caller found project-wide yet. Not yet
 * raw_bytes_match-diffed.
 */
void DrawQuadOffsetXU(TexturedRect *rect, s16 depth, s32 dx, s32 du) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(rect->x0 + dx, rect->y0, depth);
    GXTexCoord2s16(rect->u0 + du, rect->v0);

    GXPosition3s16(rect->x1 + dx, rect->y0, depth);
    GXTexCoord2s16(rect->u1 + du, rect->v0);

    GXPosition3s16(rect->x1 + dx, rect->y1, depth);
    GXTexCoord2s16(rect->u1 + du, rect->v1);

    GXPosition3s16(rect->x0 + dx, rect->y1, depth);
    GXTexCoord2s16(rect->u0 + du, rect->v1);
}

/**
 * @note Address: 0x800A5840
 * @note Size: 0xE4
 *
 * DrawQuad's own vertex shape (POS3s16 + TEXCOORD2s16, no color), with
 * only x0/x1 shifted by dx - y/u/v untouched. Real 3-argument
 * (rect, depth, dx) shape confirmed via direct disasm AND its 11 real call
 * sites project-wide (game/SoundOptionsMenuDraw.c), all of which were
 * previously declared with a bogus, unused 4th "selectMask" argument -
 * same dead-register class as DrawQuadOffsetY's own SoundOptionsMenuDraw.c
 * callers, confirmed by direct disasm showing no 4th-argument register
 * read anywhere in this function's body. Not yet raw_bytes_match-diffed.
 */
void DrawQuadOffsetX(TexturedRect *rect, s16 depth, s32 dx) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(rect->x0 + dx, rect->y0, depth);
    GXTexCoord2s16(rect->u0, rect->v0);

    GXPosition3s16(rect->x1 + dx, rect->y0, depth);
    GXTexCoord2s16(rect->u1, rect->v0);

    GXPosition3s16(rect->x1 + dx, rect->y1, depth);
    GXTexCoord2s16(rect->u1, rect->v1);

    GXPosition3s16(rect->x0 + dx, rect->y1, depth);
    GXTexCoord2s16(rect->u0, rect->v1);
}
