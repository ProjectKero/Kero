#include <dolphin/types.h>
#include "main.h"
#include "game/BottleCapGallery.h"
#include "game/UpdateBottleCapGallery.h"
#include "game/BottleCapState.h"
#include "game/UpdateBottleCapState.h"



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
    BottleCapGallery *state = g_bottleCapState;

    StepBottleCapGallery(g_bottleCapState, arg);
    if (g_frameUpdateSuspended == 0) {
        UpdateBottleCapGallery(state);
    }
}
