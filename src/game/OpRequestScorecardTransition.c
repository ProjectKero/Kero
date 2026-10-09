#include <dolphin/types.h>
#include "game/KeroVM.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/SeedPreviewTransitionParams.h"
#include "game/OpRequestScorecardTransition.h"


/**
 * @note Address: 0x8002A800
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Entry 345 of the 508-entry g_keroNatives dispatch table
 * (.data:0x80166C58, see game/KeroVM.h). `record` is dead.
 * Calls `SeedPreviewTransitionParams(stack[-1])` then requests a transition to
 * `GAME_STATE_SCORECARD` (9), same idiom as
 * OpRequestEndingTransition.c.
 */
void OpRequestScorecardTransition(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SeedPreviewTransitionParams(argStack[-1]);
    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    g_nextGameStateIndex = GAME_STATE_SCORECARD;
}
