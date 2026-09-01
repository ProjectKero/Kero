#ifndef _GAME_GAME
#define _GAME_GAME

#include <dolphin/types.h>

void GameInit(void);
void PollForResetOrDiscError(int param);
void MaybeShowDiscErrorMessage(s32 code);
void MainLoop(void);

int ClearStartupFlag(int);
void ClearPadSlotFlags(u32 mask);

typedef void (*GameTickFunc)(int);
GameTickFunc SetGameTickCallback(GameTickFunc newCallback);

int SetDVDCallback(int enable);

void MaybeStopControllerMotors(int enable);
void MaybeFlushControllerFlags(void);

s32 MaybeSetRenderOption(s32 code, u32 value);
void MaybeSetSlotOption(s32 slot, s32 code, s32 value);

/* g_useSyncDvdRead (0x8029C054) selects between ServiceStreamBuffer's sync
 * vs async DVD read path (see game/StreamBuffer.c) - both setters real,
 * true 100% (game/sweep/sweep_8012E548.c). */
void MaybeSetAsyncDvdRead(void);
void MaybeSetDvdReadMode(s32 useSync);

#endif
