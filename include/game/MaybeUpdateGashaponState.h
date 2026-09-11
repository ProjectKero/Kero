#ifndef GAME_MAYBEUPDATEGASHAPONSTATE
#define GAME_MAYBEUPDATEGASHAPONSTATE

#include <dolphin/types.h>

/* Real 1-arg signature - `arg` is MainLoop's own per-frame `elapsed`
 * value (game/MainLoop.c: `g_gameStates[i].update` is invoked as
 * `(void(*)(s32, void*))update(elapsed, &g_gameStates[i])` in the 30Hz
 * path), confirmed via direct disasm: this function reads r3 at entry
 * and forwards it unchanged as fn_80071E98's own 2nd argument. The
 * `void(void)` shape used by GameStates.c's own dispatch-table cast is
 * this project's established uniform `GameStateFunc` convention (see
 * that file's own top comment), not evidence of a real 0-arg signature. */
void MaybeUpdateGashaponState(s32 arg);

#endif
