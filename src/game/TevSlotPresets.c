#include <dolphin/types.h>
#include <dolphin/gx/GXTev.h>
#include <dolphin/gx/GXTexture.h>
#include "game/game.h"

extern void MaybeResetTevStage(s32 a);
extern void MaybeSetTevStageParam(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void fn_801305D8(s32 a, s32 b);
extern void fn_801324AC(s32 a);
extern void fn_80132510(s32 a, s32 b, s32 c, s32 d);
extern void fn_8013257C(s32 a, s32 b, s32 c);
extern void fn_8013261C(s32 a, s32 b, s32 c, s32 d);
extern void fn_80132684(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void fn_801326FC(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void fn_80132798(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void fn_80132810(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void fn_8013331C(s32 a, s32 b, s32 c, s32 d, s32 e);

/* Adjacent .sdata2 (read-only) word pair, together forming one GXColorS10
 * literal (real declared type - see this function's own use below); dtk's
 * symbol table splits it into 2 separate 4-byte objects since it doesn't
 * know the real grouping. */
extern s32 lbl_8029E350;
extern s32 lbl_8029E354;

/**
 * @note Address: 0x8007A8DC
 * @note Size: 0x3C4
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8007A4F4_text.s).
 * Resets 5 render "slots" (0-4) to specific TEV-color/blend presets via a
 * cluster of still-unported helpers (fn_80132510/fn_8013257C/fn_8013261C/
 * fn_80132684/fn_801326FC/fn_80132798/fn_80132810), sets 3 render options
 * (codes 0x10B/0x10C/0x10D - packed 32-bit color-ish constants), links the
 * 4 configured slots together via fn_8013331C(0,0,1,2,3), then calls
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
    fn_801324AC(2);
    fn_80132510(0, 1, 4, 0x3C);
    fn_80132510(1, 1, 4, 0x3C);
    GXInvalidateTexAll();
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 2, 0);
    fn_8013261C(0, 1, 1, 0xFF);
    fn_80132798(0, 0xF, 8, 0xE, 2);
    fn_80132810(0, 0, 0, 0, 0, 0);
    fn_80132684(0, 7, 4, 6, 1);
    fn_801326FC(0, 1, 0, 0, 0, 0);
    MaybeSetSlotOption(0, 0x1D, 0xC);
    MaybeSetSlotOption(0, 0x1E, 0x1C);
    fn_8013257C(0, 0, 0);

    fn_8013261C(1, 1, 2, 0xFF);
    fn_80132798(1, 0xF, 8, 0xE, 0);
    fn_80132810(1, 0, 0, 1, 0, 0);
    fn_80132684(1, 7, 4, 6, 0);
    fn_801326FC(1, 1, 0, 0, 0, 0);
    MaybeSetSlotOption(1, 0x1D, 0xD);
    MaybeSetSlotOption(1, 0x1E, 0x1D);
    fn_8013257C(1, 0, 0);

    fn_8013261C(2, 0, 0, 0xFF);
    fn_80132798(2, 0xF, 8, 0xC, 0);
    fn_80132810(2, 0, 0, 0, 1, 0);
    fn_80132684(2, 4, 7, 7, 0);
    fn_801326FC(2, 0, 0, 0, 1, 0);
    fn_8013257C(2, 0, 0);

    fn_8013261C(3, 0xFF, 0xFF, 0xFF);
    fn_80132798(3, 1, 0, 0xE, 0xF);
    fn_80132810(3, 0, 0, 0, 1, 0);
    fn_80132684(3, 7, 7, 7, 7);
    fn_801326FC(3, 0, 0, 0, 1, 0);
    fn_8013257C(3, 0, 0);
    MaybeSetSlotOption(3, 0x1D, 0xE);

    MaybeSetSlotOption(4, 1, 1);
    MaybeSetSlotOption(4, 4, 1);

    GXSetTevColorS10(GX_TEVREG0, *(GXColorS10 *) &lbl_8029E350);

    MaybeSetRenderOption(0x10B, 0xE258);
    MaybeSetRenderOption(0x10C, 0xB30000B6);
    MaybeSetRenderOption(0x10D, 0xFF00FF80);
    fn_8013331C(0, 0, 1, 2, 3);
    fn_801305D8(0, 0);
    fn_801305D8(1, 0);
    fn_801305D8(2, 0);
    fn_801305D8(3, 0);
}
