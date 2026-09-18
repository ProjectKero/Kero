#include <dolphin/types.h>
#include "game/fn_8008AF9C.h"
#include "game/MaybeUpdateBottleCapGallery.h"


extern s32 g_frameUpdateSuspended;
extern s32 lbl_8029C138;

/**
 * @note Address: 0x8008AF50
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Per-frame update for game state 15 (bocap) - sibling of
 * ExitBottleCapState (game/BottleCapState.c). Same shape as
 * UpdatePicwickState/UpdateVsSetupState.
 */
void UpdateBottleCapState(s32 arg) {
    s32 stateId = lbl_8029C138;

    fn_8008AF9C(lbl_8029C138, arg);
    if (g_frameUpdateSuspended == 0) {
        MaybeUpdateBottleCapGallery(stateId);
    }
}
