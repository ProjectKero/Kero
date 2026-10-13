#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/game.h"
#include "game/GameStates.h"
#include "game/main.h"
#include "game/TevSlotOption.h"
#include "game/RenderPipeline.h"
#include "thp/THPPlayer.h"
#include "game/RenderPipelineState.h"

/* The THP player's drawing: the sample's THPDraw.c on the game's render
 * state.
 *
 * Deferred code generation emits the functions in reverse definition
 * order; they are defined here in the sample's order. */
#pragma defer_codegen on


/**
 * @note Address: 0x8007ACA0
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Puts back the TEV color register THPGXYuv2RgbSetup overwrote. The
 * sample resets the whole GX state it changed; the game only restores
 * its cached TEV color 0.
 */
void THPGXRestore(void) {
    GXSetTevColor(GX_TEVREG0, g_renderState.tevColorCache[0]);
}

/**
 * @note Address: 0x8007A8DC
 * @note Size: 0x3C4
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 2 (rawdiff)
 *
 * Sets up the TEV to combine the Y, U and V textures into RGB. The game
 * goes through its own render-state setters (with vertex format 0)
 * rather than the sample's direct GX calls and leaves the projection,
 * viewport and blend state to its caller.
 */
void THPGXYuv2RgbSetup(GXRenderModeObj *rmode) {
    SetTexCoordGenCount(2);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    DisableTexCoordGen(1, 1, 4, 0x3C);
    GXInvalidateTexAll();
    ClearVtxDesc(0);
    SetVtxAttr(0, 9, 1, 1, 3, 0);
    SetVtxAttr(0, 0xD, 1, 1, 2, 0);
    SetTevOrder(0, 1, 1, 0xFF);
    SetTevColorIn(0, 0xF, 8, 0xE, 2);
    SetTevColorOp(0, 0, 0, 0, 0, 0);
    SetTevAlphaIn(0, 7, 4, 6, 1);
    SetTevAlphaOp(0, 1, 0, 0, 0, 0);
    SetSlotOption(0, SLOT_OPTION_K_COLOR_SEL, 0xC);
    SetSlotOption(0, SLOT_OPTION_K_ALPHA_SEL, 0x1C);
    SetTevSwapMode(0, 0, 0);

    SetTevOrder(1, 1, 2, 0xFF);
    SetTevColorIn(1, 0xF, 8, 0xE, 0);
    SetTevColorOp(1, 0, 0, 1, 0, 0);
    SetTevAlphaIn(1, 7, 4, 6, 0);
    SetTevAlphaOp(1, 1, 0, 0, 0, 0);
    SetSlotOption(1, SLOT_OPTION_K_COLOR_SEL, 0xD);
    SetSlotOption(1, SLOT_OPTION_K_ALPHA_SEL, 0x1D);
    SetTevSwapMode(1, 0, 0);

    SetTevOrder(2, 0, 0, 0xFF);
    SetTevColorIn(2, 0xF, 8, 0xC, 0);
    SetTevColorOp(2, 0, 0, 0, 1, 0);
    SetTevAlphaIn(2, 4, 7, 7, 0);
    SetTevAlphaOp(2, 0, 0, 0, 1, 0);
    SetTevSwapMode(2, 0, 0);

    SetTevOrder(3, 0xFF, 0xFF, 0xFF);
    SetTevColorIn(3, 1, 0, 0xE, 0xF);
    SetTevColorOp(3, 0, 0, 0, 1, 0);
    SetTevAlphaIn(3, 7, 7, 7, 7);
    SetTevAlphaOp(3, 0, 0, 0, 1, 0);
    SetTevSwapMode(3, 0, 0);
    SetSlotOption(3, SLOT_OPTION_K_COLOR_SEL, 0xE);

    SetSlotOption(4, SLOT_OPTION_COLOR_PRESET, 1);
    SetSlotOption(4, SLOT_OPTION_ALPHA_PRESET, 1);

    GXSetTevColorS10(GX_TEVREG0, (GXColorS10) {-90, 0, -114, 135});

    SetRenderOption(RENDER_OPTION_TEV_KCOLOR0, 0xE258);
    SetRenderOption(RENDER_OPTION_TEV_KCOLOR1, 0xB30000B6);
    SetRenderOption(RENDER_OPTION_TEV_KCOLOR2, 0xFF00FF80);
    SetTevSwapModeTable(0, 0, 1, 2, 3);
    SetTexObj(0, NULL);
    SetTexObj(1, NULL);
    SetTexObj(2, NULL);
    SetTexObj(3, NULL);
}

/**
 * @note Address: 0x8007A70C
 * @note Size: 0x1D0
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 3 (rawdiff)
 *
 * Draws a decoded frame's Y, U and V textures as one quad. The game
 * flushes its channel state first and draws with vertex format 0.
 */
void THPGXYuv2RgbDraw(u8 *yImage, u8 *uImage, u8 *vImage, s32 x, s32 y, s32 texWidth, s32 texHeight,
                      s32 polyWidth, s32 polyHeight) {
    GXTexObj texY;
    GXTexObj texU;
    GXTexObj texV;

    FlushChannelState();
    GXInitTexObj(&texY, yImage, texWidth, texHeight, GX_TF_I8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texY, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texY, GX_TEXMAP0);
    GXInitTexObj(&texU, uImage, texWidth >> 1, texHeight >> 1, GX_TF_I8, GX_CLAMP, GX_CLAMP,
                 GX_FALSE);
    GXInitTexObjLOD(&texU, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texU, GX_TEXMAP1);
    GXInitTexObj(&texV, vImage, texWidth >> 1, texHeight >> 1, GX_TF_I8, GX_CLAMP, GX_CLAMP,
                 GX_FALSE);
    GXInitTexObjLOD(&texV, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texV, GX_TEXMAP2);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(x, y, 0);
    GXTexCoord2u16(0, 0);
    GXPosition3s16(x + polyWidth, y, 0);
    GXTexCoord2u16(1, 0);
    GXPosition3s16(x + polyWidth, y + polyHeight, 0);
    GXTexCoord2u16(1, 1);
    GXPosition3s16(x, y + polyHeight, 0);
    GXTexCoord2u16(0, 1);
    GXEnd();
}
