#ifndef GAME_SWEEP_DATA_UPDATESAVECARDWRITEPHASE_H
#define GAME_SWEEP_DATA_UPDATESAVECARDWRITEPHASE_H

#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/GameSystem.h"

s32 UpdateSaveCardWritePhase(SaveSlotSelectState *state, PadSlot *pad, f32 dt);

#endif
