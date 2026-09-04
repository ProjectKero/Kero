#ifndef _GAME_GAME
#define _GAME_GAME

#include <dolphin/types.h>
#include "game/RenderPipelineState.h"

void GameInit(void);
void PollForResetOrDiscError(s32 dvdState);
void MaybeShowDiscErrorMessage(s32 code);
void MainLoop(void);

int ClearStartupFlag(int);
void ClearPadSlotFlags(u32 mask);

/* NOT a per-frame game tick despite the old placeholder name - real
 * behavior confirmed via game/StreamBuffer.c's ServiceStreamBuffer: this
 * callback is invoked from INSIDE the DVD async-read wait loop, called
 * with the current DVDCommandBlock status - a real DVD_STATE_* value
 * (dolphin/dvd.h; a plain #define'd s32 in both this project's and
 * pikmin2's real SDK, no named enum type exists to use instead) - as its
 * argument whenever that status is in the real "still in progress" range
 * (not on the DVD_STATE_END success exit). The default installed
 * callback (main.c's PollForResetOrDiscError) draws disc-error UI for
 * exactly the DVD_STATE_* codes that mean "waiting on the user" -
 * confirmed via game/DiscErrorMessage.c's own comment, which
 * independently corroborates this call path. */
typedef void (*DvdStreamStatusCallback)(s32 dvdState);
DvdStreamStatusCallback SetDvdStreamStatusCallback(DvdStreamStatusCallback newCallback);

int SetDVDCallback(int enable);

void MaybeStopControllerMotors(int enable);
void MaybeFlushControllerFlags(void);

void MaybeSetSlotOption(s32 slot, s32 code, s32 value);

/* g_useSyncDvdRead (0x8029C054) selects between ServiceStreamBuffer's sync
 * vs async DVD read path (see game/StreamBuffer.c) - both true 100%
 * (game/DvdReadMode.c). */
void SetAsyncDvdRead(void);
void SetDvdReadMode(s32 useSync);

#endif
