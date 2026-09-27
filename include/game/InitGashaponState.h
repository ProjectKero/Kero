#ifndef GAME_INITGASHAPONSTATE
#define GAME_INITGASHAPONSTATE

#include <dolphin/types.h>

void InitGashaponState(void);

/* The Gashapon state, allocated by InitGashaponState and freed by
 * ExitGashaponState; NULL otherwise. */
extern void *g_gashaponState;

#endif
