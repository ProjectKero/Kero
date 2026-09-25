#ifndef GAME_SWEEP_DATA_FN_80071E98
#define GAME_SWEEP_DATA_FN_80071E98

#include <dolphin/types.h>

/* Real canonical signature (real direct caller: game/
 * MaybeUpdateGashaponState.c) is 2-arg - game/sweep_data/
 * sweep_data_8016A5F8.c only ever takes this address for
 * dispatch-table storage, never calls it directly. */
void fn_80071E98(void *state, s32 arg);

#endif
