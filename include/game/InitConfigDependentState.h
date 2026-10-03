#ifndef GAME_INITCONFIGDEPENDENTSTATE
#define GAME_INITCONFIGDEPENDENTSTATE

#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/SaveSlotSelectState.h"

s32 InitConfigDependentState(SaveSlotSelectState *state, PadSlot *pad, f32 dt);

#endif
