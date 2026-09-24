#ifndef _GAME_GAME
#define _GAME_GAME

#include <dolphin/types.h>
#include "game/RenderPipelineState.h"

void PollForResetOrDiscError(s32 dvdState);
void MaybeShowDiscErrorMessage(s32 code);
void MainLoop(void);

int DVDSetAutoFatalMessaging(int enable);

void MaybeStopControllerMotors(int enable);
void MaybeFlushControllerFlags(void);

s32 MaybeSetSlotOption(s32 slot, s32 code, u32 value);

#endif
