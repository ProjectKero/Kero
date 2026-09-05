#include <dolphin/types.h>
#include "game/fn_8008AF9C.h"
#include "game/MaybeUpdateBottleCapGallery.h"


extern s32 g_frameUpdateSuspended;
extern s32 lbl_8029C138;

/**
 * @note Address: 0x8008AF50
 * @note Size: 0x4C
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8008AE7C_text.s).
 * Per-frame update for game state 15 (bocap) - sibling of
 * MaybeExitBottleCapState (game/BottleCapState.c), split into this file since the
 * 2 real addresses aren't contiguous. Same shape as
 * MaybeUpdatePicwickState/MaybeUpdateVsSetupState - see that file's own
 * comment. True 100%.
 */
void MaybeUpdateBottleCapState(s32 arg) {
    s32 stateId = lbl_8029C138;

    fn_8008AF9C(lbl_8029C138, arg);
    if (g_frameUpdateSuspended == 0) {
        MaybeUpdateBottleCapGallery(stateId);
    }
}
