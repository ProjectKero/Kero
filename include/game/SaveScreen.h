#ifndef _GAME_SAVESCREEN
#define _GAME_SAVESCREEN

#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/SaveSlotSelectState.h"

s32 PollCardStatusChange(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 PollCardStatusOrCancel(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 ReprobeCardAfterUnmount(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 RunSaveConfirmPopup(SaveSlotSelectState *state, PadSlot *pad, f32 dt);

#endif
