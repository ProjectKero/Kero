#include <dolphin/types.h>

extern void fn_8005B4A8(s32 a, s32 b);
extern void fn_8005DD34(s32 a);

extern s32 lbl_8029C048;
extern s32 lbl_8029C0C0;

/**
 * @note Address: 0x8005B45C
 * @note Size: 0x4C
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8005B354_text.s).
 * Per-frame update for game state 4, a 3-tab FROGS/ITEMS/OPTIONS
 * management screen shown by the hub-world companion character
 * "Basket-kun" (English localization: Picwick, whose avatar appears in
 * the screen's own corner) - CORRECTED, was misidentified as a
 * "basketball minigame" from the basket%s.db asset filename alone;
 * confirmed via a real screenshot of the menu. Sibling of
 * MaybeExitInventoryState (game/InventoryState.c), split into this file
 * since the 2 real addresses aren't contiguous. Same shape as
 * MaybeUpdateVsSetupState/MaybeUpdateBocapState: forwards to a real update
 * function with the mode's own state-ID global (lbl_8029C0C0) plus the
 * caller's arg, then - only while lbl_8029C048 (a shared "state
 * transition in progress" flag, real name/purpose not independently
 * confirmed) is 0 - calls a 2nd per-mode function with the (pre-update)
 * state-ID value. True 100%.
 */
void MaybeUpdateInventoryState(s32 arg) {
    s32 stateId = lbl_8029C0C0;

    fn_8005B4A8(lbl_8029C0C0, arg);
    if (lbl_8029C048 == 0) {
        fn_8005DD34(stateId);
    }
}
