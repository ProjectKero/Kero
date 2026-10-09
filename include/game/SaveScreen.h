#ifndef GAME_SAVESCREEN_H
#define GAME_SAVESCREEN_H

#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/SaveSlotSelectState.h"
#include "game/SaveSlotSelect.h"

void SetSaveScreenMessageText(const char *text);

s32 IsSaveScreenMessageFinished(void);

s32 PollCardStatusChange(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 PollCardStatusOrCancel(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 ReprobeCardAfterUnmount(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 RunSaveConfirmPopup(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
void DrawSaveScreenTextCrawl(SaveSlotSelectState *state);
s32 SaveScreenPhase14(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveScreenPhase9(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
void InitSaveScreenState(void);
void ExitSaveScreenState(void);
void UpdateSaveScreenState(s32 elapsedFrames);
s32 UpdateSaveScreenActorState(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 WaitAndFadeSaveScreenTransition(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 InitConfigDependentState(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 UpdateSaveCardMountPhase(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 UpdateSaveCardWritePhase(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 ValidateSaveRecordMagicChecksum(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveScreenPhase8(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
void PrepareSaveCardFile(SaveSlotSelectState *state);
s32 BuildOrRepairSaveRecord(SaveSlotSelectState *state, PadSlot *pad, f32 dt);

#endif
