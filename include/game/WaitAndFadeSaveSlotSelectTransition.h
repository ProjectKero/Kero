#ifndef GAME_WAITANDFADESAVESLOTSELECTTRANSITION_H
#define GAME_WAITANDFADESAVESLOTSELECTTRANSITION_H

#include <dolphin/types.h>
#include "game/SaveSlotSelectState.h"
#include "game/GameSystem.h"

s32 WaitAndFadeSaveSlotSelectTransition(SaveSlotSelectState *state, PadSlot *pad, f32 elapsedSeconds);
s32 ProbeSaveSlotSelectCard(SaveSlotSelectState *state, PadSlot *pad, f32 elapsedSeconds);

#endif
