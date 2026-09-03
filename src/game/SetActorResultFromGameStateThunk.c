#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/GameState.h"

extern s32 Thunk_8006F76C(void);
extern s32 Thunk_8009DB04(void);

/**
 * @note Address: 0x80026E7C
 * @note Size: 0x50
 *
 * Real logic 100% confirmed via ground-truth disasm. Only uses `dest`
 * (writes its own `result` field), never touches `list`. Dispatches on
 * the current g_gameStateIndex: state 7 stores Thunk_8006F76C()'s
 * return value into `dest->result`, state 10 stores Thunk_8009DB04()'s
 * instead; any other state leaves `dest->result` untouched. Both
 * thunks were previously mis-declared `void` in their auto-integrated
 * m2c-sweep files (game/sweep/sweep_8006F76C.c, sweep_8009DB04.c) even
 * though each is a genuine tail call forwarding fn_8008ADFC's real s32
 * return value - fixed both to `s32`/`return` (byte-identical either
 * way, but the void declaration was UB for any caller reading the
 * result, per this project's kero_never_accept_mismatched_externs
 * standing lesson).
 */
void MaybeSetActorResultFromGameStateThunk(ActorEventRecord *dest, s32 *list) {
    if (g_gameStateIndex == GAME_STATE_RESULTS) {
        dest->result = Thunk_8006F76C();
    } else if (g_gameStateIndex == GAME_STATE_MOVIE) {
        dest->result = Thunk_8009DB04();
    }
}
