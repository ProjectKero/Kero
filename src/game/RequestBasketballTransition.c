#include <dolphin/types.h>
#include <game/GameState.h>
#include "m2c_macros.h"

/**
 * @note Address: 0x8002AE74
 * @note Size: 0x20
 *
 * Requests a transition of the top-level game-state machine (see
 * include/game/GameState.h) to state 4 - confirmed by this function's
 * own real body (byte-exact m2c-sweep match): sets the 0x1000
 * "transition pending" bit and the next-state index MainLoop reads.
 * True 100%. Graduated out of the sweep pile.
 */
void MaybeRequestBasketballTransition(void) {
    extern s8 lbl_8029C0C4;

    lbl_8029C0C4 = 0;
    g_gameStateFlags |= 0x1000;
    g_nextGameStateIndex = GAME_STATE_BASKETBALL;
}
