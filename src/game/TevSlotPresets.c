#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/TevStageSetters.h"
#include "game/DrawEngineFlush.h"
#include "game/thp/ThpPlayer.h"
#include "game/RenderPipelineState.h"



/* One GXColorS10 literal that dtk splits into two words. */
extern s32 lbl_8029E350;
extern s32 lbl_8029E354;

/**
 * @note Address: 0x8007A8DC
 * @note Size: 0x3C4
 * @note Match: 100% (fuzzy)
 *
 * Resets render slots 0-4 to fixed TEV color/blend presets, sets render
 * options 0x10B-0x10D, and links slots 0-3 via SetTevSwapModeTable.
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

    GXSetTevColorS10(GX_TEVREG0, *(GXColorS10 *) &lbl_8029E350);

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
 * Calls GXSetTevColor(GX_TEVREG0, ...) with the current cached color at
 * the shared render-state global's own +0xAF4 field (the same field
 * game/DrawEngineFlush.c's own flush routine forwards from, under its
 * own `flags & 0x200` condition). Was previously unclaimed; sole real
 * caller at 0x8007b55c, itself still fully unclaimed.
 */
void ThpGXRestore(void) {
    GXSetTevColor(GX_TEVREG0, *(GXColor *) &g_renderState.tevColorCache[0]);
}
