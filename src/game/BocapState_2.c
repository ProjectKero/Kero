#include <dolphin/types.h>

extern void fn_8008AF9C(s32 a, s32 b);
extern void fn_8008BA30(s32 a);

extern s32 lbl_8029C048;
extern s32 lbl_8029C138;

/**
 * @note Address: 0x8008AF50
 * @note Size: 0x4C
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8008AE7C_text.s).
 * Per-frame update for game state 15 (bocap) - sibling of
 * MaybeExitBocapState (game/BocapState.c), split into this file since the
 * 2 real addresses aren't contiguous. Same shape as
 * MaybeUpdateBasketballState/MaybeUpdateVsSetupState - see that file's own
 * comment. True 100%.
 */
void MaybeUpdateBocapState(s32 arg) {
    s32 stateId = lbl_8029C138;

    fn_8008AF9C(lbl_8029C138, arg);
    if (lbl_8029C048 == 0) {
        fn_8008BA30(stateId);
    }
}
