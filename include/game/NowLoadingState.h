#ifndef GAME_NOWLOADINGSTATE_H
#define GAME_NOWLOADINGSTATE_H

#include <dolphin/types.h>

/* Real 0-arg body (the logo router only reads g_pendingStageIndex/g_pendingPlayMode) -
 * declared with the slot's own `s32` elapsed-tick argument, which this
 * function never reads, to match g_gameStates' own update slot's type
 * (game/GameState.h's GameStateUpdateFunc), so the table can store it
 * without a cast. */
void UpdateNowLoadingState(s32 elapsedFrames);

void ExitNowLoadingState(void);
void InitNowLoadingState(void);

#endif
