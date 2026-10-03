#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include <dolphin/gx.h>
#include "game/game.h"
#include "game/SetSlotOption.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/TevStageSetters.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawGradientQuad.h"
#include "game/DrawTiledScrollBackground.h"

/**
 * @note Address: 0x80099CA0
 * @note Size: 0xB4
 * @note Match: 100% (fuzzy)
 *
 * Draws a scrolling tiled grid of quads covering the full 640x480
 * screen: `uv`'s texture coords are shared by every tile (only
 * x0/y0/x1/y1 vary per tile), each tile is `tileW`x`tileH` screen
 * pixels, and `span` is a scroll-phase value - the grid's starting
 * X/Y are `span % tileW`/`-(span % tileH)`, so incrementing `span`
 * over time scrolls the whole pattern smoothly without repositioning
 * individual tiles. The inner loop starts an extra fixed 0x80 (128px)
 * further left than the phase alone requires, guaranteeing the
 * leftmost column starts off-screen so no gap shows at the left edge.
 * The `& 0xFFFFFFFFu` mask on `y1` is semantically inert but required
 * to reproduce retail's exact register allocation - do not remove it as
 * dead code.
 */
void DrawTiledScrollBackground(TexturedRect *uv, s32 depth, s32 span, s32 tileW, s32 tileH) {
    TexturedRect rect = *uv;
    s32 y0 = -(span % tileH);
    s32 x;
    s32 y;
    s32 x0 = span % tileW;

    for (y = y0; y < 0x1E0; y += tileH) {
        s32 y1 = y + tileH;

        for (x = x0 - 0x80; x < 0x280; x += tileW) {
            rect.x0 = (s16) x;
            rect.y0 = (s16) y;
            rect.x1 = (s16) (x + tileW);
            rect.y1 = (s16) (y1 & 0xFFFFFFFFu);
            DrawQuad(&rect, depth);
        }
    }
}

/**
 * @note Address: 0x80099D54
 * @note Size: 0x1D8
 * @note Match: 100% (fuzzy)
 *
 * A general render-state-reset-and-draw primitive, not language-select
 * specific: unbinds the current text texture, resets a handful of render/
 * slot/channel/Tev options, then draws a full-screen (640x480) untextured
 * quad in immediate mode with a top-to-bottom color gradient - the top 2
 * vertices get `colorTop`, the bottom 2 get `colorBottom` (each a packed
 * 0xRRGGBBAA word, read back byte by byte from the stack). Called from
 * DrawLanguageSelectMenu as `(0xFF, 0xFF)`.
 */
void DrawFullscreenGradientQuad(s32 colorTop, s32 colorBottom) {
    u8 *top = (u8 *) &colorTop;
    u8 *bottom = (u8 *) &colorBottom;

    BindTextTexture(-1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);
    SetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 1);
    SetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
    SetChannelParams(0, 9, 0, 1);
    SetChannelParams(2, 9, 0, 1);
    SetTexCoordGenCount(0);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    ClearVtxDesc(0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);
    FlushChannelState();

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(0, 0, 1);
    GXColor4u8(top[0], top[1], top[2], top[3]);
    GXPosition3s16(0x280, 0, 1);
    GXColor4u8(top[0], top[1], top[2], top[3]);
    GXPosition3s16(0x280, 0x1E0, 1);
    GXColor4u8(bottom[0], bottom[1], bottom[2], bottom[3]);
    GXPosition3s16(0, 0x1E0, 1);
    GXColor4u8(bottom[0], bottom[1], bottom[2], bottom[3]);
    GXEnd();
}
