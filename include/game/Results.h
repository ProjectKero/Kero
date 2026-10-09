#ifndef GAME_RESULTS_H
#define GAME_RESULTS_H

#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/ChampionLevel.h"
#include "game/ResultsScreenContext.h"
#include "game/GameSystem.h"
#include "game/GameSystem_2.h"
#include "game/ResultsPhases.h"
#include "game/Character.h"
#include "game/Actor.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/DrawQuad.h"
#include "game/TextBanner.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/TypewriterText.h"
#include "game/WidgetRecord.h"
#include "game/WidgetRecords.h"

/* The results prompt popup's owner hook; it draws the popup itself. */
s32 DrawResultsPromptPopup(PadTriggerPopupRecord *record, s32 op, s32 arg);

void DrawResultsScreen(ResultsScreenContext *ctx);

void SetResultsWidgetText(s32 col, s32 row, char *text);

s32 TickResultsQuadWidget(void *self, s32 mode, u32 dtBits);

void FreeResultsWidget(void);

void CreateResultsWidget(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

s32 IsResultsMessageFinished(void);

s32 AwardRandomBonus(void);

s32 FindBestTimePlayer(void);

s32 GetResultsValue(s32 arg);

void AssignResultsPlaceBanners(s32 show);

void SetResultsMessageText(const char *text);

void ShiftAndStoreHistoryByte(s32 value);

s32 UpdateResultsMoneyCountPhase(ResultsScreenContext *ctx, PadSlot *pad, f32 dt);

s32 UpdateResultsPopupPhase(ResultsScreenContext *ctx, PadSlot *pad, f32 dt);

s32 UpdateResultsTallyPhase(ResultsScreenContext *ctx, PadSlot *pad, f32 dt);

s32 UpdateResultsDigitRollPhase(ResultsScreenContext *ctx, PadSlot *pad, f32 dt);

s32 UpdateResultsDigitRevealPhase(ResultsScreenContext *ctx, PadSlot *pad, f32 dt);

s32 UpdateResultsFadeOutPhase(ResultsScreenContext *ctx, PadSlot *pad, f32 dt);

s32 ResultsIdlePhase(ResultsScreenContext *ctx, PadSlot *pad, f32 dt);

void *SpawnCharacterActor(Character character);

s32 UpdateResultsLeavePhase(ResultsScreenContext *ctx, PadSlot *pad, f32 dt);

void UpdateResultsState(s32 elapsedFrames);

void ExitResultsState(void);

void InitResultsState(void);

/* Each character's voice bank, an index into g_sfxBanks. */
extern u8 g_resultsCostumes[CHARACTER_COUNT];

/* The ids of the one to three models spawned for each character, a
 * negative id ending the list early. */
extern s8 g_characterModelParts[CHARACTER_COUNT][3];

/* The award picture's rectangle (drawn from the second texture, texCache[1]). */
extern TexturedRect g_resultsAwardRect;

/* The banner, money counter, popup and score tally rectangles. */
extern TexturedRect g_resultsRects[16];

/* The award icons' texture rectangles, indexed by scale record type minus 0xF. */
extern FloatUvUvCorners g_resultsAwardUvs[6];

#endif
