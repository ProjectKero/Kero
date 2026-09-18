#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/GameState.h"
#include "game/fn_800767B8.h"


/**
 * @note Address: 0x8002A800
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Entry 345 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * Calls `fn_800767B8(stack[-1])` then requests a transition to
 * `GAME_STATE_SCORECARD` (9), same idiom as
 * OpRequestEndingTransition.c.
 */
void OpRequestScorecardTransition(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    fn_800767B8(argStack[-1]);
    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    g_nextGameStateIndex = GAME_STATE_SCORECARD;
}
