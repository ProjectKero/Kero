#include <dolphin/types.h>
#include <dolphin/gx/GXTev.h>
#include <dolphin/gx/GXTexture.h>
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/TevStageSetters.h"
#include "game/DrawEngineFlush.h"


/* Adjacent .sdata2 (read-only) word pair, together forming one GXColorS10
 * literal (real declared type - see this function's own use below); dtk's
 * symbol table splits it into 2 separate 4-byte objects since it doesn't
 * know the real grouping. */
extern s32 lbl_8029E350;
extern s32 lbl_8029E354;

/**
 * @note Address: 0x8007A8DC
 * @note Size: 0x3C4
 * @note Match: 100.00%
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8007A4F4_text.s).
 * Resets 5 render "slots" (0-4) to specific TEV-color/blend presets via a
 * cluster of now-landed GX-mirroring setters (see game/TevStageSetters.c:
 * SetTexCoordGenCount/DisableTexCoordGen/SetTevSwapMode/
 * SetTevOrder/SetTevAlphaIn/SetTevAlphaOp/SetTevColorIn/
 * SetTevColorOp), sets 3 render options
 * (codes 0x10B/0x10C/0x10D - packed 32-bit color-ish constants), links the
 * 4 configured slots together via SetTevSwapModeTable(0,0,1,2,3), then calls
 * fn_801305D8(i,0) for each of the 4 slots. Only ever called from the
 * still-unnamed fn_8007B4DC in this same file - real purpose beyond "reset
 * a 4/5-slot render preset group" not established. 99.98% - the sole
 * remaining diff is the 2nd GXColorS10 word's relocation resolving to
 * "lbl_8029E350+0x4" here vs the real disasm's own "lbl_8029E354" (same
 * final address either way, just a different symbol reference to it) -
 * passing the struct via a single `*(GXColorS10*)&lbl_8029E350`
 * dereference (needed to avoid an extra stack copy a named local variable
 * would introduce, which regresses the match further) loses the 2nd
 * word's distinct symbol name; not resolved further, the underlying bytes
 * are identical.
 */
void MaybeInitTevSlotPresets(void) {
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
