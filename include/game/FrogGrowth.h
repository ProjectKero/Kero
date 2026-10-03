#ifndef GAME_FROGGROWTH_H
#define GAME_FROGGROWTH_H

#include <dolphin/types.h>
#include "game/ActorEventRecord.h"

/* Event ops on SaveSlotData.frogGrowth. */
void OpGrowFrogs(ActorEventRecord *record, void *stack);
void OpSetFrogGrowth3(ActorEventRecord *record, void *stack);
void OpSetFrogGrowth1(ActorEventRecord *record, void *stack);

#endif
