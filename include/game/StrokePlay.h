#ifndef GAME_STROKEPLAY_H
#define GAME_STROKEPLAY_H

#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/GameSystem.h"
#include "game/Scene.h"
#include "game/KeroVM.h"

s32 UpdateStrokePlayTransitionPhase(LevelData *level, PadSlot *pad, f32 dt);

s32 SkipStrokePlayCourseIntro(LevelData *ctx, PadSlot *pad, f32 dt);

s32 UpdateStrokePlayCameraPhase(LevelData *level, PadSlot *pad, f32 dt);

s32 UpdateStrokePlayDialogPhase(LevelData *level, PadSlot *pad, f32 dt);

void PickStrokePlayKinds(void);

void ApplyStrokePlayAimInput(struct LevelData *levelData, SceneView *view, PadSlot *pad, f32 dt);

s32 AdvanceStrokePlayTurn(LevelData *levelData, PadSlot *pad, f32 dt);

s32 DispatchStrokePlayAimReaction(LevelData *level, PadSlot *pad, f32 dt);

s32 UpdateStrokePlayPowerPhase(LevelData *level, PadSlot *pad, f32 dt);

s32 SetupStrokePlayAimTurnState(LevelData *level, PadSlot *pad, f32 dt);

s32 SetupStrokePlayTurnState(LevelData *level, PadSlot *pad, f32 dt);

s32 AutoAdvanceStrokePlayPicwickMenu(LevelData *ctx, PadSlot *pad, f32 dt);

void UpdateLevelStateStrokePlay(s32 elapsedFrames);

void ExitLevelStateStrokePlay(void);

void InitLevelStateStrokePlay(void);

s32 GetStrokePlayGrade(s32 kind);

s32 GetStrokePlayThrowKind(void);

/* Stores `kind` into the 8-bit g_strokePlayThrowKind. */
void SetStrokePlayThrowKind(s32 kind);

/* Stores `rampUp` into the 8-bit g_strokePlayRampUp. Its caller,
 * OpSetStrokePlayRampGate, passes a script argument word as it is. */
void SetStrokePlayRampGate(s32 rampUp);

/* Set by OpSetUseEventTick: while nonzero, stroke play ticks its scene
 * through the shared per-actor-event tick instead of TickChampionSceneFrame. */
extern u8 g_useEventTick;

extern u8 g_strokePlayThrowKind;

/* A counter the course scripts use, kept in game/StrokePlay.c (KeroNatives reads it). */
extern u8 g_scriptCounter;

extern u8 g_strokePlayCameraStarted;

extern f32 g_strokePlayFrozenPower; /* the power meter value the stop press froze */

extern f32 g_strokePlayPhaseTime;   /* seconds in the current stroke-play phase, reset on each phase entry */

extern f32 g_strokePlayRamp;        /* eases toward 1.0 or 0.0 as g_strokePlayRampUp selects */

#endif
