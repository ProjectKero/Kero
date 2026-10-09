#ifndef GAME_SAVESLOTSELECTPHASES_H
#define GAME_SAVESLOTSELECTPHASES_H

#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/GameSystem_2.h"
#include "game/SaveSlotSelectState.h"
#include "game/SaveSlotSelect.h"

/* One save slot select phase: returns the next phase, or -1 to stay. */
typedef s32 (*SaveSlotSelectPhaseHandler)(SaveSlotSelectState *state, PadSlot *pad, f32 dt);

#endif
