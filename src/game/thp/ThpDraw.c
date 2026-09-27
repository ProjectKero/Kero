#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/TevStageSetters.h"
#include "game/DrawEngineFlush.h"
#include "game/thp/ThpPlayer.h"
#include "game/RenderPipelineState.h"

/* The THP player's drawing: the sample's THPDraw.c on the game's render
 * state. */

static const GXColorS10 yuvToRgbColor = {-90, 0, -114, 135};

/**
 * @note Address: 0x8007A70C
 * @note Size: 0x1D0
 * @note Match: 100.00% (fuzzy)
 *
 * Draws a decoded frame's Y, U and V textures as one quad.
 */
void ThpGXYuv2RgbDraw(u8 *yTexture, u8 *uTexture, u8 *vTexture, s32 x, s32 y, s32 textureWidth,
                      s32 textureHeight, s32 polygonWidth, s32 polygonHeight) {
    GXTexObj yTexObj;
    GXTexObj uTexObj;
    GXTexObj vTexObj;

    MaybeFlushChannelState();
    GXInitTexObj(&yTexObj, yTexture, textureWidth, textureHeight, GX_TF_I8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&yTexObj, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&yTexObj, GX_TEXMAP0);
    GXInitTexObj(&uTexObj, uTexture, textureWidth >> 1, textureHeight >> 1, GX_TF_I8, GX_CLAMP, GX_CLAMP,
                 GX_FALSE);
    GXInitTexObjLOD(&uTexObj, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&uTexObj, GX_TEXMAP1);
    GXInitTexObj(&vTexObj, vTexture, textureWidth >> 1, textureHeight >> 1, GX_TF_I8, GX_CLAMP, GX_CLAMP,
                 GX_FALSE);
    GXInitTexObjLOD(&vTexObj, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&vTexObj, GX_TEXMAP2);

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(x, y, 0);
    GXTexCoord2u16(0, 0);
    GXPosition3s16(x + polygonWidth, y, 0);
    GXTexCoord2u16(1, 0);
    GXPosition3s16(x + polygonWidth, y + polygonHeight, 0);
    GXTexCoord2u16(1, 1);
    GXPosition3s16(x, y + polygonHeight, 0);
    GXTexCoord2u16(0, 1);
    GXEnd();
}

/**
 * @note Address: 0x8007A8DC
 * @note Size: 0x3C4
 * @note Match: 100.00% (fuzzy)
 *
 * Sets up the TEV to combine the Y, U and V textures into RGB.
 */
void ThpGXYuv2RgbSetup(GXRenderModeObj *rmode) {
    SetTexCoordGenCount(2);
    DisableTexCoordGen(0, 1, 4, 0x3C);
    DisableTexCoordGen(1, 1, 4, 0x3C);
    GXInvalidateTexAll();
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 2, 0);
    SetTevOrder(0, 1, 1, 0xFF);
    SetTevColorIn(0, 0xF, 8, 0xE, 2);
    SetTevColorOp(0, 0, 0, 0, 0, 0);
    SetTevAlphaIn(0, 7, 4, 6, 1);
    SetTevAlphaOp(0, 1, 0, 0, 0, 0);
    MaybeSetSlotOption(0, SLOT_OPTION_K_COLOR_SEL, 0xC);
    MaybeSetSlotOption(0, SLOT_OPTION_K_ALPHA_SEL, 0x1C);
    SetTevSwapMode(0, 0, 0);

    SetTevOrder(1, 1, 2, 0xFF);
    SetTevColorIn(1, 0xF, 8, 0xE, 0);
    SetTevColorOp(1, 0, 0, 1, 0, 0);
    SetTevAlphaIn(1, 7, 4, 6, 0);
    SetTevAlphaOp(1, 1, 0, 0, 0, 0);
    MaybeSetSlotOption(1, SLOT_OPTION_K_COLOR_SEL, 0xD);
    MaybeSetSlotOption(1, SLOT_OPTION_K_ALPHA_SEL, 0x1D);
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
    MaybeSetSlotOption(3, SLOT_OPTION_K_COLOR_SEL, 0xE);

    MaybeSetSlotOption(4, SLOT_OPTION_COLOR_PRESET, 1);
    MaybeSetSlotOption(4, SLOT_OPTION_ALPHA_PRESET, 1);

    GXSetTevColorS10(GX_TEVREG0, yuvToRgbColor);

    SetRenderOption(RENDER_OPTION_TEV_KCOLOR0, 0xE258);
    SetRenderOption(RENDER_OPTION_TEV_KCOLOR1, 0xB30000B6);
    SetRenderOption(RENDER_OPTION_TEV_KCOLOR2, 0xFF00FF80);
    SetTevSwapModeTable(0, 0, 1, 2, 3);
    fn_801305D8(0, 0);
    fn_801305D8(1, 0);
    fn_801305D8(2, 0);
    fn_801305D8(3, 0);
}

/**
 * @note Address: 0x8007ACA0
 * @note Size: 0x38
 * @note Match: 100.00% (fuzzy)
 *
 * Puts back the TEV color register ThpGXYuv2RgbSetup overwrote.
 */
void ThpGXRestore(void) {
    GXSetTevColor(GX_TEVREG0, *(GXColor *) &g_renderState.tevColorCache[0]);
}
