#ifndef GAME_FROGGROWTH_H
#define GAME_FROGGROWTH_H

#include <dolphin/types.h>
#include "game/KeroVM.h"

/* Event ops on SaveSlotData.frogGrowth. */
void OpGrowFrogs(KeroFiber *record, void *stack);
void OpSetFrogGrowth3(KeroFiber *record, void *stack);
void OpSetFrogGrowth1(KeroFiber *record, void *stack);

#endif
