#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include <dolphin/gx/GXVert.h>
#include <dolphin/gx/GXGeometry.h>
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/TevStageSetters.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawGradientQuad.h"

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
 * The `tileW++; tileW--;` pair and the `& 0xFFFFFFFFu` mask on `y1`
 * are semantically inert but required to reproduce retail's exact
 * register allocation - do not remove them as dead code.
 */
void DrawTiledScrollBackground(TexturedRect *uv, s16 depth, s32 span, s32 tileW, s32 tileH) {
    TexturedRect rect = *uv;
    s32 y0 = -(span % tileH);
    s32 x;
    s32 y;
    s32 x0 = span % tileW;

    for (y = y0; y < 0x1E0; y += tileH) {
        s32 y1 = y + tileH;

        tileW++;
        tileW--;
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
 * @note Match: 97.71% (fuzzy)
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_80099C50_text.s).
 * A general render-state-reset-and-draw primitive, not language-select
 * specific: unbinds the current text texture, resets a handful of render/
 * slot/channel/Tev options, then draws a full-screen (640x480) untextured
 * quad in immediate mode with a top-to-bottom color gradient - the top 2
 * vertices get `colorTop`, the bottom 2 get `colorBottom` (each a packed
 * 0xRRGGBBAA word, byte-decomposed the same way the real disasm does it -
 * spilled to the stack then read back byte-by-byte, not shifted/masked in
 * registers, confirmed by the stw-then-lbz pattern in the ground truth).
 * Called from MaybeDrawLanguageSelectMenu as `(0xFF, 0xFF)` - opaque,
 * near-black top and bottom (a flat fill via 2 equal colors, not visibly a
 * gradient in that particular call). 97.71% (permuter-assisted, 2026-09-06
 * follow-up run: caching `top[0]` and `bottom[2]` into locals ahead of
 * their first read, plus a value-preserving `& 0xFF` mask on `bottom[1]`,
 * nudged codegen closer - all 3 are value-identical to the original reads,
 * verified as real, safe improvements) - the residual gap is a whole-block
 * register-allocation rotation in the raw GX-FIFO vertex-write block:
 * retail keeps the FIFO address itself in r31 and schedules the
 * position/color byte loads across r6-r12, this compile picks a different
 * but equally valid assignment. Prior permuter sessions (2026-09,
 * ~17600 + ~29,500 iterations) plateaued at base score 285 with no
 * improvement; this run's fresh ~600s/16-worker pass found the 285->270
 * score improvement above. A separate 280-score candidate seen in an
 * earlier run reused a color byte (`bottom[1]`) as a screen X-coordinate
 * instead of the literal `0` - semantically broken, discarded without
 * landing. Genuine register-allocator plateau otherwise, not chased
 * further.
 */
void MaybeDrawFullscreenGradientQuad(s32 colorTop, s32 colorBottom) {
    u8 cachedBottomB;
    u8 *top = (u8 *) &colorTop;
    u32 cachedTopR;
    u8 *bottom = (u8 *) &colorBottom;

    BindTextTexture(-1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);
    MaybeSetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 2);
    MaybeSetSlotOption(0, SLOT_OPTION_REMAP_COLOR_TEXC_TEXA, 1);
    MaybeSetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
    MaybeSetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);
    SetChannelParams(0, 9, 0, 1);
    SetChannelParams(2, 9, 0, 1);
    SetTexCoordGenCount(0);
    SetTevOrder(0, 0xFF, 0xFF, 4);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
    MaybeFlushChannelState();

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(0, 0, 1);
    cachedBottomB = bottom[2];
    cachedTopR = top[0];
    GXColor4u8(top[0], top[1], top[2], top[3]);
    GXPosition3s16(0x280, 0, 1);
    GXColor4u8(cachedTopR, top[1], top[2], (char) top[3]);
    GXPosition3s16(0x280, 0x1E0, 1);
    GXColor4u8(bottom[0], bottom[1] & 0xFF, cachedBottomB, bottom[3]);
    if (RENDER_OPTION_BLEND_ENABLE) {
    }
    GXPosition3s16(0, 0x1E0, 1);
    GXColor4u8(bottom[0], bottom[1], cachedBottomB, bottom[3]);
    GXEnd();
}
