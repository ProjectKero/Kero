#ifndef GAME_STROKEPLAY_H
#define GAME_STROKEPLAY_H

#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/GameSystem.h"
#include "game/GameSystem_2.h"
#include "game/Scene.h"
#include "game/KeroVM.h"

s32 UpdateStrokePlayTransitionPhase(LevelData *level, PadSlot *pad, f32 dt);

s32 TryClaimFlaggedSlot(LevelData *ctx, PadSlot *pad, f32 dt);

s32 UpdateStrokePlayCameraPhase(LevelData *level, PadSlot *pad, f32 dt);

s32 UpdateStrokePlayDialogPhase(LevelData *level, PadSlot *pad, f32 dt);

void PickStrokePlayKinds(void);

void ApplyStrokePlayAimInput(struct LevelData *level, SceneView *view, PadSlot *pad, f32 dt);

s32 AdvanceStrokePlayTurn(LevelData *level, PadSlot *pad, f32 dt);

s32 DispatchStrokePlayAimReaction(LevelData *level, PadSlot *pad, f32 dt);

s32 UpdateStrokePlayPowerPhase(LevelData *level, PadSlot *pad, f32 dt);

s32 SetupStrokePlayAimTurnState(LevelData *level, PadSlot *pad, f32 dt);

s32 SetupStrokePlayTurnState(LevelData *level, PadSlot *pad, f32 dt);

s32 AutoAdvanceStrokePlayThrowResult(LevelData *ctx, PadSlot *pad, f32 dt);

void UpdateLevelStateStrokePlay(s32 elapsedFrames);

void ExitLevelStateStrokePlay(void);

void InitLevelStateStrokePlay(void);

s32 GetStrokePlayGrade(s32 kind);

s32 GetStrokePlayThrowKind(void);

/* arg0 is s32-wide here, not s8: the real body (game/
 * StateByte8029C142Cluster.c) only ever STORES this into an 8-bit
 * global (`g_strokePlayThrowKind = arg0`), which truncates identically via
 * `stb` no matter how wide the incoming parameter is declared - see
 * SetStrokePlayRampGate's own comment below for the sibling case. */
void SetStrokePlayThrowKind(s32 arg0);

/* arg0 is s32-wide here, not s8: the real body (game/
 * StateByte8029C142Cluster.c) only ever STORES this into an 8-bit
 * global (`g_strokePlayRampUp = arg0`), which truncates identically via
 * `stb` no matter how wide the incoming parameter is declared - so
 * widening it lets the real caller (game/
 * KeroNatives_80029FFC.c's OpSetStrokePlayRampGate,
 * which forwards a raw un-narrowed argSlot word) use this header
 * directly. Verified 100% fuzzy-matched on both this function and its
 * caller after this change. */
void SetStrokePlayRampGate(s32 arg0);

/* Set by OpStoreEventStateByte: while nonzero, stroke play ticks its scene
 * through the shared per-actor-event tick instead of TickChampionSceneFrame. */
extern u8 g_useEventTick;

extern u8 g_strokePlayThrowKind;

extern u8 g_strokePlayCameraStarted;

extern f32 g_strokePlayFrozenPower; /* the power meter value the stop press froze */

extern f32 g_strokePlayPhaseTime;   /* seconds in the current stroke-play phase, reset on each phase entry */

extern f32 g_strokePlayRamp;        /* eases toward 1.0 or 0.0 as g_strokePlayRampUp selects */

#endif
