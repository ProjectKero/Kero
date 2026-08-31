#ifndef _GAME_GAME
#define _GAME_GAME

#include <dolphin/types.h>

void GameInit(void);
void PollForResetOrDiscError(int param);
void MainLoop(void);

int ClearStartupFlag(int);
void ClearPadSlotFlags(u32 mask);

typedef void (*GameTickFunc)(int);
GameTickFunc SetGameTickCallback(GameTickFunc newCallback);

int SetDVDCallback(int enable);

void MaybeStopControllerMotors(int enable);
void MaybeFlushControllerFlags(void);
void WaitForResetQueue(void);

s32 MaybeSetRenderOption(s32 code, u32 value);
void MaybeSetSlotOption(s32 slot, s32 code, s32 value);

#endif
