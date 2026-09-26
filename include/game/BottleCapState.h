#ifndef _GAME_BOTTLECAPSTATE
#define _GAME_BOTTLECAPSTATE

#include <dolphin/types.h>

/* The Bottle Cap gallery state's own private blob pointer: a 0x1F90-byte
 * GameHeapAlloc'd blob, zeroed and filled by MaybeInitBottleCapState,
 * freed and NULLed by ExitBottleCapState. */
extern void *g_bottleCapState;

#endif
