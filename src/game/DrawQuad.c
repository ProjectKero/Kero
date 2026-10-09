#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawQuad.h"
#include "game/game.h"
#include "game/GameStates.h"
#include "game/main.h"
#include "game/TevSlotOption.h"
#include "game/RenderPipeline.h"

/**
 * @note Address: 0x800A5A48
 * @note Size: 0xD8
 * @note Match: 100% (fuzzy)
 *
 * Same as DrawColoredQuad but with no color output; relies on the
 * caller's channel/material color.
 */
void DrawQuad(TexturedRect *rect, s32 depth) {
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
 * @note Address: 0x800A52D8
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * Identical body to `EnableBlendingA` - a real duplicate (2 distinct
 * call sites presumably wanted their own separate symbol), not a
 * mistake.
 */
void EnableBlendingB(void) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
}

/**
 * @note Address: 0x800A52B0
 * @note Size: 0x28
 * @note Match: 100.00% (fuzzy)
 *
 * A real, tiny wrapper - just enables blending
 * (`SetRenderOption(0x1B, 1)`) without any of
 * `SetTexturedBlendState`'s other slot/TEV setup.
 */
void EnableBlendingA(void) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
}

/**
 * @note Address: 0x800A51F0
 * @note Size: 0xC0
 * @note Match: 100.00% (fuzzy)
 *
 * Called from 12 real, still-unclaimed sites project-wide - a shared
 * render-state setup helper. Turns on blending (`SetRenderOption(0x1B, 1)`,
 * RenderOptionCode 0x1B = `blendEnable`), then installs TEV stage presets on
 * 2 stages via `SetSlotOption` (now independently landed, see
 * game/SetSlotOption.c) - stage 0: color preset 2
 * (`ApplyTevColorPreset` presetId 2, code 1) then a colorIn
 * correction-table remap (code 2, table index 0), same pair for alpha (codes
 * 4/5, presetId 2/table index 0); stage 1: color preset 1 then its own
 * colorIn remap (codes 1/2, table index 1), same for alpha (codes 4/5) - then
 * flips TEV stage 0 from disabled-texturing (`SetTevOrder(0, 0xFF, 0xFF, 4)`,
 * `0xFF`=`GX_TEXMAP_NULL`-style sentinel + `SetTexCoordGenCount(0)`) to
 * enabled-texturing (`SetTevOrder(0, 0, 0, 4)` + `SetTexCoordGenCount(1)`),
 * channel 4 throughout. Reads as "set up alpha-blended textured drawing"
 * given the call pattern; the exact END USE (which real drawing path wants
 * this specific preset combination) stays a `Maybe`.
 */
void SetTexturedBlendState(void) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);

    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 0);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 0);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);

    SetTevOrder(0, 0xFF, 0xFF, 4);
    SetTexCoordGenCount(0);
    SetTevOrder(0, 0, 0, 4);
    SetTexCoordGenCount(1);
}

/**
 * @note Address: 0x800A5148
 * @note Size: 0xA8
 * @note Match: 100.00% (fuzzy)
 *
 * Same shape as SetTevPresetA above, but only 2 Tev stages and
 * channel params (0, 0) instead of (1, 1).
 */
void SetTevPresetB(s32 flush) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    SetChannelParams(0, 8, 0);
    SetChannelParams(2, 8, 0);
    if (flush != 0) {
        FlushChannelState();
    }
}

/**
 * @note Address: 0x800A5084
 * @note Size: 0xC4
 * @note Match: 100.00% (fuzzy)
 *
 * Same render-state Tev-preset shape as DrawLanguageSelectMenu's
 * own inline setup (game/LanguageSelectMenuDraw.c) and
 * THPGXYuv2RgbSetup (thp/THPDraw.c) - a 3-stage Tev
 * config plus channel 0/2 params, only flushing if `flush` is nonzero.
 */
void SetTevPresetA(s32 flush) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    SetChannelParams(0, 8, 1);
    SetChannelParams(2, 8, 1);
    if (flush != 0) {
        FlushChannelState();
    }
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
