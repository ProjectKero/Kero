#ifndef _GAME_ATTRACTMODE
#define _GAME_ATTRACTMODE

#include <dolphin/types.h>
#include "game/GameSystem.h"

s32 DispatchAttractModeAimReaction(void *ctx_, PadSlot *pad, f32 dt);
s32 SetupAimTurnState(void *ctx_, PadSlot *pad, f32 dt);
s32 SetupBallisticPowerTurnState(void *ctx_, PadSlot *pad);
s32 UpdateAttractModeCameraPhase(void *ctx_, void *pad, f32 dt);
s32 UpdateAttractModeDialogPhase(void *ctx_, PadSlot *pad, f32 dt);
s32 UpdateAttractModePowerPhase(void *ctx_, PadSlot *pad, f32 dt);
s32 UpdateAttractModeRetryPhase(void *ctx_, PadSlot *pad, f32 dt);

#endif
