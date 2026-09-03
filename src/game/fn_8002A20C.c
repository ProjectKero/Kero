#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/GameState.h"

extern u8 lbl_8029C174[1];

/**
 * @note Address: 0x8002A20C
 * @note Size: 0x20
 *
 * Entry 496 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. Stores `list[-1]` (truncated
 * to a byte) into `lbl_8029C174`, sets `g_gameStateFlags`'s
 * pending-transition bit, and requests a transition to
 * `GAME_STATE_ENDING` (18) - the same idiom as
 * HubTransitionAwaitMovieState.c's `g_nextGameStateIndex = ...;
 * g_gameStateFlags |= 0x1000;`. True 100%.
 */
void fn_8002A20C(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    lbl_8029C174[0] = (u8) args[-1];
    g_gameStateFlags |= 0x1000;
    g_nextGameStateIndex = GAME_STATE_ENDING;
}
