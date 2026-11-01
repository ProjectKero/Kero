#include <dolphin/types.h>
#include "game/DrawColoredQuadAtCorners.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXVert.h"
#include "game/DrawQuad.h"
#include "game/TevSlotOption.h"
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"
#include "game/VertexFormats.h"
#include "game/DrawFloatUvRectQuad.h"

/* Both colour channels take the texture as `mode` says, flushed when
 * `flush` is set. */
static inline void SetQuadChannels(s32 mode, s32 flush) {
    SetChannelParams(0, CHANNEL_FIELD_MAT_SRC, mode);
    SetChannelParams(2, CHANNEL_FIELD_MAT_SRC, mode);
    if (flush != 0) {
        FlushChannelState();
    }
}

/**
 * @note Address: 0x800A5E64
 * @note Size: 0xE0
 * @note Match: 100%
 *
 * The widget/UI system's core screen-space quad primitive (~44 call
 * sites): draws `rect` as one GX_QUADS quad, TL/TR/BR/BL, with
 * POS3f32(x, y, depth) + TEXCOORD2s16(u, v) per vertex. The caller sets up
 * the GX_VTXFMT0 vertex descriptor. Some callers hold their rects in other
 * forms (HubRect's two f32s, the widgets' u32[6] copies, byte-indexed
 * tables) and cast them; the union in the header covers those.
 */
void DrawFloatUvRectQuad(FloatUvRect *rect, f32 depth) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(rect->x0, rect->y0, depth);
    GXTexCoord2s16(rect->uv.u0, rect->uv.v0);
    GXPosition3f32(rect->x1, rect->y0, depth);
    GXTexCoord2s16(rect->uv.u1, rect->uv.v0);
    GXPosition3f32(rect->x1, rect->y1, depth);
    GXTexCoord2s16(rect->uv.u1, rect->uv.v1);
    GXPosition3f32(rect->x0, rect->y1, depth);
    GXTexCoord2s16(rect->uv.u0, rect->uv.v1);
    GXEnd();
}

/**
 * @note Address: 0x800A5D30
 * @note Size: 0x134
 * @note Match: 100%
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
    GXTexCoord2s16(rect->uv.u0, rect->uv.v0);
    GXPosition3f32(rect->x1, rect->y0, depth);
    GXColor4u8(r, g, b, a);
    GXTexCoord2s16(rect->uv.u1, rect->uv.v0);
    GXPosition3f32(rect->x1, rect->y1, depth);
    GXColor4u8(r, g, b, a);
    GXTexCoord2s16(rect->uv.u1, rect->uv.v1);
    GXPosition3f32(rect->x0, rect->y1, depth);
    GXColor4u8(r, g, b, a);
    GXTexCoord2s16(rect->uv.u0, rect->uv.v1);
    GXEnd();
}

/**
 * @note Address: 0x800A5C34
 * @note Size: 0xFC
 * @note Match: 100%
 *
 * DrawFloatUvRectQuad with the corners shifted by dx along x only.
 */
void DrawFloatUvRectQuadOffsetX(FloatUvRect *rect, f32 depth, f32 dx) {
    FloatUvRect r = *rect;

    r.x0 += dx;
    r.x1 += dx;

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(r.x0, r.y0, depth);
    GXTexCoord2s16(r.uv.u0, r.uv.v0);
    GXPosition3f32(r.x1, r.y0, depth);
    GXTexCoord2s16(r.uv.u1, r.uv.v0);
    GXPosition3f32(r.x1, r.y1, depth);
    GXTexCoord2s16(r.uv.u1, r.uv.v1);
    GXPosition3f32(r.x0, r.y1, depth);
    GXTexCoord2s16(r.uv.u0, r.uv.v1);
    GXEnd();
}

/**
 * @note Address: 0x800A5B20
 * @note Size: 0x114
 * @note Match: 100%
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
    GXTexCoord2s16(r.uv.u0, r.uv.v0);
    GXPosition3f32(r.x1, r.y0, depth);
    GXTexCoord2s16(r.uv.u1, r.uv.v0);
    GXPosition3f32(r.x1, r.y1, depth);
    GXTexCoord2s16(r.uv.u1, r.uv.v1);
    GXPosition3f32(r.x0, r.y1, depth);
    GXTexCoord2s16(r.uv.u0, r.uv.v1);
    GXEnd();
}

/**
 * @note Address: 0x800A5A48
 * @note Size: 0xD8
 * @note Match: 100%
 *
 * Same as DrawColoredQuad but with no color output; relies on the
 * caller's channel/material color. Draws `rect` as a textured,
 * screen-space quad in TL/TR/BR/BL order with POS3s16(x, y, depth) +
 * TEXCOORD2s16(u, v) per vertex. DrawQuad and DrawColoredQuad are the
 * game's basic 2D UI primitives (buttons, backgrounds, highlight boxes).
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

/**
 * @note Address: 0x800A5924
 * @note Size: 0x124
 * @note Match: 100%
 *
 * Draws `rect` as one textured, colored quad (TL/TR/BR/BL, POS3s16 +
 * COLOR4u8 + TEXCOORD2s16 per vertex) at `depth`. `color` is a packed
 * 0xRRGGBBAA word, read byte by byte.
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
 * @note Match: 100%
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
 * @note Match: 100%
 *
 * DrawQuad with x0/x1 shifted by dx and u0/u1 shifted by du; y/v are
 * untouched. Works on a stack copy of the rect.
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
 * @note Match: 100%
 *
 * DrawQuad with y0/y1 shifted by dy; x/u/v are untouched. Works on a stack
 * copy of the rect. Called from game/FrontEnd.c's main-menu icon row and
 * SoundOptionsMenuDraw's row-highlight box.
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
 * @note Match: 100%
 *
 * DrawQuad with the position shifted by (dx, dy); u/v are untouched. Works
 * on a stack copy of the rect. Called from SoundOptionsMenuDraw's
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
 * @note Match: 100%
 *
 * DrawQuad with the position shifted by (dx, dy) and u shifted by du; v is
 * untouched. Works on a stack copy of the rect.
 */
void DrawQuadOffsetXYU(TexturedRect *rect, s16 depth, s32 dx, s32 dy, s16 du) {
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
 * @note Match: 100%
 *
 * DrawColoredQuad with the rect's position shifted by (dx, dy); u/v are
 * untouched. Works on a stack copy of the rect.
 * `color` is a packed 0xRRGGBBAA word, read byte by byte.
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
 * @note Match: 100%
 *
 * Same as `EnableBlendingA`.
 */
void EnableBlendingB(void) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, TRUE);
}

/**
 * @note Address: 0x800A52B0
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Just enables blending
 * (`SetRenderOption(0x1B, 1)`) without any of
 * `SetTexturedBlendState`'s other slot/TEV setup.
 */
void EnableBlendingA(void) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, TRUE);
}

/**
 * @note Address: 0x800A51F0
 * @note Size: 0xC0
 * @note Match: 100%
 *
 * A shared render-state setup helper with 12 callers. Turns on blending
 * (`SetRenderOption(0x1B, 1)`, RenderOptionCode 0x1B = `blendEnable`),
 * then installs TEV stage presets on 2 stages via `SetSlotOption` -
 * stage 0: color preset 2
 * (`ApplyTevColorPreset` presetId 2, code 1) then a colorIn
 * correction-table remap (code 2, table index 0), same pair for alpha (codes
 * 4/5, presetId 2/table index 0); stage 1: color preset 1 then its own
 * colorIn remap (codes 1/2, table index 1), same for alpha (codes 4/5) - then
 * flips TEV stage 0 from disabled-texturing (`SetTevOrder(0, 0xFF, 0xFF, 4)`,
 * `0xFF`=`GX_TEXMAP_NULL`-style sentinel + `SetTexCoordGenCount(0)`) to
 * enabled-texturing (`SetTevOrder(0, 0, 0, 4)` + `SetTexCoordGenCount(1)`),
 * channel 4 throughout. Reads as "set up alpha-blended textured drawing"
 * given the call pattern; which drawing path wants this specific preset
 * combination is unknown.
 */
void SetTexturedBlendState(void) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, TRUE);

    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 0);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 0);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);

    SetTevOrder(0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    SetTexCoordGenCount(0);
    SetTevOrder(0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    SetTexCoordGenCount(1);
}

/**
 * @note Address: 0x800A5148
 * @note Size: 0xA8
 * @note Match: 100%
 *
 * Same shape as SetColoredTexturedQuadState above, but only 2 Tev stages and
 * channel params (0, 0) instead of (1, 1).
 */
void SetTexturedQuadState(s32 flush) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, TRUE);
    SetPosS16TexVtxFormat();
    SetQuadChannels(0, flush);
}

/**
 * @note Address: 0x800A5084
 * @note Size: 0xC4
 * @note Match: 100%
 *
 * Same render-state Tev-preset shape as DrawLanguageSelectMenu's
 * own inline setup (LanguageSelectMenuDraw) and
 * THPGXYuv2RgbSetup (thp/THPDraw.c) - a 3-stage Tev
 * config plus channel 0/2 params, only flushing if `flush` is nonzero.
 */
void SetColoredTexturedQuadState(s32 flush) {
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, TRUE);
    SetPosS16TexVtxFormat();
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    SetQuadChannels(1, flush);
}

/**
 * @note Address: 0x800A4FA8
 * @note Size: 0xDC
 * @note Match: 100%
 *
 * Draws an explicit screen-space box (x0, y0)-(x1, y1) using `uvRect`'s
 * texture coordinates only: a stack copy of `uvRect` gets its position
 * replaced by the 4 corner arguments. Its callers (DrawShopGlowPanelsAndReadouts)
 * pass 4 literal corners and `depth` 1.
 */
void DrawQuadAtCorners(TexturedRect *uvRect, s16 depth, s32 x0, s32 y0, s32 x1, s32 y1) {
    TexturedRect r = *uvRect;

    r.x0 = x0;
    r.x1 = x1;
    r.y0 = y0;
    r.y1 = y1;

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
 * @note Match: 100%
 *
 * Draws a quad with four arbitrary corner points and `uvRect`'s texture
 * coordinates. The vertices go out as (x0, y0), (x1, y1), (x3, y3),
 * (x2, y2) with texture corners (u0, v0), (u1, v0), (u1, v1), (u0, v1), so
 * callers list the corners column by column.
 *
 * Identical to DrawQuadAtPointsF; the game keeps the copies as separate functions.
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
 * @note Match: 100%
 *
 * Draws a quad with four arbitrary corner points and `uvRect`'s texture
 * coordinates, DrawQuadAtPoints with a float depth (truncated to s16).
 * Its one caller (game/Shop.c) passes the corners of a rotated background
 * quad.
 */
void DrawQuadAtPointsF(TexturedRect *uvRect, s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3, f32 depth) {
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
 * @note Address: 0x800A4CAC
 * @note Size: 0x130
 * @note Match: 100%
 *
 * The colored counterpart of DrawQuadAtCorners: draws an explicit
 * screen-space box with `uvRect`'s texture coordinates and a packed
 * 0xRRGGBBAA `color`, read back byte by byte. Its callers
 * (DrawShopGlowPanelsAndReadouts) pass a color built from a per-item
 * highlight-glow byte, 4 literal corners and `depth` 1.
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
