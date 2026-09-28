#ifndef GAME_SAVESLOTSELECTPHASES_H
#define GAME_SAVESLOTSELECTPHASES_H

#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/SaveSlotSelectState.h"
#include "game/WaitAndFadeSaveSlotSelectTransition.h"

/* One save slot select phase: returns the next phase, or -1 to stay. */
typedef s32 (*SaveSlotSelectPhaseHandler)(SaveSlotSelectState *state, PadSlot *pad, f32 dt);

s32 fn_8009D238(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 fn_8009CDCC(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 fn_8009CCE8(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 fn_8009C960(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 fn_8009C48C(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 fn_8009B8C4(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 fn_8009BC80(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 fn_8009B8AC(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 fn_8009AA3C(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 fn_8009B638(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 fn_8009B51C(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 fn_8009C1A4(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 fn_8009BF64(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 fn_8009B514(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 fn_8009B50C(SaveSlotSelectState *state, PadSlot *pad, f32 dt);

#endif
