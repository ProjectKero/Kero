#include <dolphin/types.h>
#include "game/KeroVM.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/RequestBottleCapTransition.h"

/**
 * @note Address: 0x8002A718
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Requests a transition to game state 15 ("bocap" feature) by setting
 * g_nextGameStateIndex and MainLoop's own pending-transition bit
 * (g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING). The flags-OR must be written before
 * the index store (not the "natural" order) to match retail's real
 * register roles - a recurring tie-break across all 6
 * RequestXxxTransition siblings.
 */
void RequestBottleCapTransition(KeroFiber *record, void *stack) {
    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    g_nextGameStateIndex = GAME_STATE_BOTTLE_CAP;
}
