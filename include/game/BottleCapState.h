#ifndef _GAME_BOTTLECAPSTATE
#define _GAME_BOTTLECAPSTATE

#include <dolphin/types.h>
#include "game/BottleCapGallery.h"

/* The Bottle Cap gallery state's own private blob pointer: a 0x1F90-byte
 * Z_Malloc'd blob, zeroed and filled by InitBottleCapState,
 * freed and NULLed by ExitBottleCapState. */
extern BottleCapGallery *g_bottleCapState;

#endif
