#ifndef GAME_UPDATEVSARENASTATE
#define GAME_UPDATEVSARENASTATE

#include <dolphin/types.h>

/* Real 1-arg signature - forwards unchanged as UpdateVsArenaSetupState's
 * own `catchUpFrames` (see that function's own header), confirmed via
 * direct disasm: this function reads r3 at entry and forwards it
 * unchanged as that call's 2nd argument, same as this project's other
 * Update*State siblings (see game/UpdateGashaponState.h's own
 * comment for the shared `GameStateUpdateFunc` per-slot convention). */
void UpdateVsArenaState(s32 catchUpFrames);

#endif
