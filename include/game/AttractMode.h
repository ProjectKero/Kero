#ifndef _GAME_ATTRACTMODE
#define _GAME_ATTRACTMODE

#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameSystem.h"

s32 DispatchAttractModeAimReaction(LevelData *level, PadSlot *pad, f32 dt);
s32 SetupAimTurnState(LevelData *level, PadSlot *pad, f32 dt);
s32 SetupBallisticPowerTurnState(LevelData *level, PadSlot *pad, f32 dt);
s32 UpdateAttractModeCameraPhase(LevelData *level, PadSlot *pad, f32 dt);
s32 UpdateAttractModeDialogPhase(LevelData *level, PadSlot *pad, f32 dt);
s32 UpdateAttractModePowerPhase(LevelData *level, PadSlot *pad, f32 dt);
s32 UpdateAttractModeRetryPhase(LevelData *level, PadSlot *pad, f32 dt);

/* Attract mode's phase table (sweep_data_8016E728.c). */
extern LevelPhaseHandler g_attractModePhaseHandlers[10];

#endif
