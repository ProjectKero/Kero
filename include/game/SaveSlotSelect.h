#ifndef GAME_SAVESLOTSELECT_H
#define GAME_SAVESLOTSELECT_H

#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/GameSettings.h"
#include "game/TextLinePair.h"
#include <dolphin/card.h>
#include "game/SaveSlotSelectState.h"
#include "game/ProbeCardStatus.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/DrawQuad.h"
#include "game/LocalizedText.h"
#include "game/GameSystem.h"
#include "game/SaveSlotSelectPhases.h"
#include <stddef.h>
#include "game/CardFileRecordScan.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/WidgetRecord.h"
#include "game/WidgetRecords.h"
#include "game/TypewriterText.h"
#include "game/Movie.h"
#include "game/SaveSlotState.h"

PadTriggerPopupRecord *OpenMemoryCardConfirmPopupAt(s16 x, s16 y, s32 selected);
s32 MemoryCardConfirmPopupCallback(PadTriggerPopupRecord *record, s32 op, s32 arg);
void DrawText(f32 scale, f32 centerX, f32 y, char *text, s32 colorArg);
void DrawTextScaledAbout(f32 scale, f32 x, f32 y, f32 unused, f32 *pivot, char *text, s32 colorArg);
void BindTextRenderState(void);
void InitSoundEngineState(void);
s32 SaveSlotPhaseHold11(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
void DrawSaveSlotSelectScreen(SaveSlotSelectState *state);
s32 SaveSlotPhaseHold17(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseHold16(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseWriteSaveFile(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseConfirmErase(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseWaitForButton(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseConfirmDeleteFile(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseConfirmFormat(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseConfirmContinue(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseConfirmSave(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
void ShowSaveScreenMessage(SaveSlotSelectState *state, s32 code);
s32 SaveSlotPhasePickSlot(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseReadSaveFile(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseScanCard(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 SaveSlotPhaseMountCard(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 WaitAndFadeSaveSlotSelectTransition(SaveSlotSelectState *state, PadSlot *pad, f32 elapsedSeconds);
s32 ProbeSaveSlotSelectCard(SaveSlotSelectState *state, PadSlot *pad, f32 elapsedSeconds);
s32 SaveSlotPhaseInit(SaveSlotSelectState *state, PadSlot *pad, f32 dt);
s32 ProbeCardStatus(SaveSlotSelectState *state, s32 channel);

/* Real 1-arg signature (game/SaveSlotSelectState.c, .text:0x8009D3E4) -
 * `elapsedFrames` real catch-up-frame count, same convention as
 * UpdateShopState/UpdateWorldHubState. */
void UpdateSaveSlotSelectState(s32 elapsedFrames);

void ExitSaveSlotSelectState(void);
void InitSaveSlotSelectState(void);
void LoadSaveSlotSelectTextureAssets(char **path, SaveSlotSelectState *ctx);

extern SaveDataBuffer g_saveDataBuffer;

#endif
