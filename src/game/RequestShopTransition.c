#include <dolphin/types.h>
#include "game/KeroVM.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/RequestShopTransition.h"

/**
 * @note Address: 0x8002AE5C
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Requests a transition to game state 5 (item Shop, per
 * [[kero_mainloop_exoskeleton]] memory). Byte-identical shape to
 * RequestBottleCapTransition (game/RequestBottleCapTransition.c).
 */
void RequestShopTransition(KeroFiber *record, void *stack) {
    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    g_nextGameStateIndex = GAME_STATE_SHOP;
}
