#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include <game/GameState.h>

/**
 * @note Address: 0x8002A838
 * @note Size: 0x18
 * @note Match: 100%
 *
 * Requests a transition to game state 9 (golf scorecard/round-summary,
 * per [[kero_mainloop_exoskeleton]] memory). Byte-identical shape to
 * RequestBottleCapTransition (game/RequestBottleCapTransition.c).
 */
void MaybeRequestScorecardTransition(ActorEventRecord *record, void *stack) {
    g_gameStateFlags |= 0x1000;
    g_nextGameStateIndex = GAME_STATE_SCORECARD;
}
