#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/GameState.h"

extern void fn_800767B8(s32 a);

/**
 * @note Address: 0x8002A800
 * @note Size: 0x38
 *
 * Entry 345 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. Calls `fn_800767B8(list[-1])`
 * then requests a transition to `GAME_STATE_SCORECARD` (9), same idiom
 * as OpRequestEndingTransition.c. True 100%.
 */
void OpRequestScorecardTransition(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    fn_800767B8(args[-1]);
    g_gameStateFlags |= 0x1000;
    g_nextGameStateIndex = GAME_STATE_SCORECARD;
}
