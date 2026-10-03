#ifndef GAME_SWEEP_DATA_BUILDORREPAIRSAVERECORD_H
#define GAME_SWEEP_DATA_BUILDORREPAIRSAVERECORD_H

#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/GameSystem.h"

s32 BuildOrRepairSaveRecord(SaveSlotSelectState *state, PadSlot *pad, f32 dt);

#endif
