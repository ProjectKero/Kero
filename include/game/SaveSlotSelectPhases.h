#ifndef GAME_SAVESLOTSELECTPHASES_H
#define GAME_SAVESLOTSELECTPHASES_H

#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/SaveSlotSelectState.h"
#include "game/WaitAndFadeSaveSlotSelectTransition.h"

/* One save slot select phase: returns the next phase, or -1 to stay. */
typedef s32 (*SaveSlotSelectPhaseHandler)(SaveSlotSelectState *state, PadSlot *pad, f32 dt);

s32 SaveSlotPhaseInit(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseMountCard(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseScanCard(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseReadSaveFile(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhasePickSlot(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseConfirmDeleteFile(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseConfirmFormat(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseWaitForButton(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseHold11(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseConfirmErase(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseWriteSaveFile(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseConfirmMessage10(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseConfirmContinue(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseHold16(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseHold17(SaveSlotSelectState *state, PadSlot *pad, f32 dt);

#endif
