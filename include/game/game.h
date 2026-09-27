#ifndef _GAME_GAME
#define _GAME_GAME

#include <dolphin/types.h>
#include "game/RenderPipelineState.h"

void PollForResetOrDiscError(s32 dvdState);
void ShowDiscErrorMessage(s32 code);
void MainLoop(void);

int DVDSetAutoFatalMessaging(int enable);

void StopControllerMotors(int enable);
void FlushControllerFlags(void);

s32 SetSlotOption(s32 slot, s32 code, u32 value);

#endif
