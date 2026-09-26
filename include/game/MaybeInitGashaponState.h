#ifndef GAME_MAYBEINITGASHAPONSTATE
#define GAME_MAYBEINITGASHAPONSTATE

#include <dolphin/types.h>

void MaybeInitGashaponState(void);

/* The Gashapon state, allocated by MaybeInitGashaponState and freed by
 * MaybeExitGashaponState; NULL otherwise. */
extern void *g_gashaponState;

#endif
