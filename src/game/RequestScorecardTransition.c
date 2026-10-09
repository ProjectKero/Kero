#include <dolphin/types.h>
#include "game/KeroVM.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/RequestScorecardTransition.h"

/**
 * @note Address: 0x8002A838
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Requests a transition to game state 9 (golf scorecard/round-summary,
 * per [[kero_mainloop_exoskeleton]] memory). Byte-identical shape to
 * RequestBottleCapTransition (game/RequestBottleCapTransition.c).
 */
void RequestScorecardTransition(KeroFiber *record, void *stack) {
    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    g_nextGameStateIndex = GAME_STATE_SCORECARD;
}
