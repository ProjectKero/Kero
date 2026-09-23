#ifndef GAME_MAYBEUPDATEGASHAPONSTATE
#define GAME_MAYBEUPDATEGASHAPONSTATE

#include <dolphin/types.h>

/* Real 1-arg signature - `arg` is MainLoop's own per-frame `elapsed`
 * value (game/MainLoop.c: `g_gameStates[i].update` is invoked as
 * `(void(*)(s32, void*))update(elapsed, &g_gameStates[i])` in the 30Hz
 * path), confirmed via direct disasm: this function reads r3 at entry
 * and forwards it unchanged as fn_80071E98's own 2nd argument. (The
 * project's earlier uniform `void(void)` table-cast shape is gone -
 * GameStates.c's own table now stores this function through the typed
 * `GameStateUpdateFunc` slot, `void(s32)`, see game/GameState.h's own
 * slot-typedef comment, so this file's real 1-arg shape matches its own
 * table slot directly.) */
void MaybeUpdateGashaponState(s32 arg);

#endif
