#ifndef GAME_SWEEP_DATA_WAITANDFADESAVESCREENTRANSITION_H
#define GAME_SWEEP_DATA_WAITANDFADESAVESCREENTRANSITION_H

#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/GameSystem.h"

s32 WaitAndFadeSaveScreenTransition(SaveSlotSelectState *state, PadSlot *pad, f32 dt);

#endif
