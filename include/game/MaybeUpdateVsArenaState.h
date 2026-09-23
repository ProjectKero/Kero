#ifndef GAME_MAYBEUPDATEVSARENASTATE
#define GAME_MAYBEUPDATEVSARENASTATE

#include <dolphin/types.h>

/* Real 1-arg signature - forwards unchanged as UpdateVsArenaSetupState's
 * own `catchUpFrames` (see that function's own header), confirmed via
 * direct disasm: this function reads r3 at entry and forwards it
 * unchanged as that call's 2nd argument, same as this project's other
 * MaybeUpdate*State siblings (see game/MaybeUpdateGashaponState.h's own
 * comment for the shared `GameStateUpdateFunc` per-slot convention). */
void MaybeUpdateVsArenaState(s32 catchUpFrames);

#endif
