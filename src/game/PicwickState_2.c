#include <dolphin/types.h>
#include "game/UpdatePicwickScreenFrame.h"
#include "game/DrawPicwickScreenFrame.h"


extern s32 g_frameUpdateSuspended;
extern s32 lbl_8029C0C0;

/**
 * @note Address: 0x8005B45C
 * @note Size: 0x4C
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8005B354_text.s).
 * Per-frame update for game state 4, a 3-tab FROGS/ITEMS/OPTIONS
 * management screen shown by the hub-world companion character
 * "Basket-kun" (English localization: Picwick, whose avatar appears in
 * the screen's own corner), confirmed via a real screenshot of the menu.
 * Sibling of
 * ExitPicwickState (game/PicwickState.c), split into this file
 * since the 2 real addresses aren't contiguous. Same shape as
 * UpdateVsSetupState/UpdateBottleCapState: forwards to a real update
 * function with the mode's own state-ID global (lbl_8029C0C0) plus the
 * caller's arg, then - only while g_frameUpdateSuspended (the project-wide
 * frame-update-suspend flag, see game/MainLoop.c's own comment for the
 * cross-file confirmation of its effect) is 0 - calls a 2nd per-mode
 * function with the (pre-update) state-ID value. True 100%.
 */
void UpdatePicwickState(s32 arg) {
    s32 stateId = lbl_8029C0C0;

    UpdatePicwickScreenFrame((void *) lbl_8029C0C0, arg);
    if (g_frameUpdateSuspended == 0) {
        DrawPicwickScreenFrame((void *) stateId);
    }
}
