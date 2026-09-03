#include <dolphin/types.h>
#include <game/GameState.h>

/**
 * @note Address: 0x8002A7E8
 * @note Size: 0x18
 *
 * true 100% - see game/RequestBocapTransition.c for why the flags-OR
 * must come before the index store (a register-allocation tie-break,
 * not a logic difference).
 * Requests a transition to game state 13 (VS mode setup, per
 * [[kero_mainloop_exoskeleton]] memory). Byte-identical shape to
 * MaybeRequestBocapTransition (game/RequestBocapTransition.c).
 */
void MaybeRequestVsSetupTransition(void) {
    g_gameStateFlags |= 0x1000;
    g_nextGameStateIndex = GAME_STATE_VS_SETUP;
}
