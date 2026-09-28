#ifndef GAME_SWEEP_DATA_FN_8009E96C
#define GAME_SWEEP_DATA_FN_8009E96C

#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/GameSystem.h"

s32 ValidateSaveRecordMagicChecksum(SaveSlotSelectState *state, PadSlot *pad, f32 dt);

#endif
