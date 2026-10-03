#ifndef GAME_SWEEP_DATA_VALIDATESAVERECORDMAGICCHECKSUM_H
#define GAME_SWEEP_DATA_VALIDATESAVERECORDMAGICCHECKSUM_H

#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/GameSystem.h"

s32 ValidateSaveRecordMagicChecksum(SaveSlotSelectState *state, PadSlot *pad, f32 dt);

#endif
