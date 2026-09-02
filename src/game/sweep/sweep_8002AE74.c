/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

/* Requests a transition of the top-level game-state machine (see
 * include/game/GameState.h) to state 4 - confirmed by this function's own
 * real body (byte-exact m2c-sweep match): sets the 0x1000 "transition
 * pending" bit and the next-state index MainLoop reads. */
void MaybeRequestBasketballTransition(void) {
    extern s32 g_gameStateFlags;

    extern s16 g_nextGameStateIndex;

    extern s8 lbl_8029C0C4;

    lbl_8029C0C4 = 0;

    g_gameStateFlags |= 0x1000;

    g_nextGameStateIndex = 4;

}

