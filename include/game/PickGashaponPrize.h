#ifndef _GAME_PICKGASHAPONPRIZE
#define _GAME_PICKGASHAPONPRIZE

#include <dolphin/types.h>
#include "game/SaveSlotState.h"

/* Picks the prize index (0-19) a gashapon capsule holds. */
u8 PickGashaponPrize(SaveSlotData *save);

#endif
