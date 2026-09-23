#ifndef GAME_MAYBEUPDATELOGOSTATE
#define GAME_MAYBEUPDATELOGOSTATE

#include <dolphin/types.h>

/* Real 0-arg body (the logo router only reads lbl_8029C070/lbl_8029C090) -
 * declared with the slot's own `s32` elapsed-tick argument, which this
 * function never reads, to match g_gameStates' own update slot's type
 * (game/GameState.h's GameStateUpdateFunc), so the table can store it
 * without a cast. */
void MaybeUpdateLogoState(s32 elapsedFrames);

#endif
