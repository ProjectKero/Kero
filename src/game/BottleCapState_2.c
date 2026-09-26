#include <dolphin/types.h>
#include "game/fn_8008AF9C.h"
#include "game/MaybeUpdateBottleCapGallery.h"
#include "game/BottleCapState.h"


extern s32 g_frameUpdateSuspended;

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
    void *state = g_bottleCapState;

    fn_8008AF9C(g_bottleCapState, arg);
    if (g_frameUpdateSuspended == 0) {
        MaybeUpdateBottleCapGallery(state);
    }
}
