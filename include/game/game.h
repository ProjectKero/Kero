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

s32 MaybeSetSlotOption(s32 slot, s32 code, u32 value);

/* g_useAsyncDvdRead (0x8029C054, was misnamed g_useSyncDvdRead) selects
 * between ServiceStreamBuffer's/ServiceLargeStreamBuffer's sync vs async DVD read path -
 * nonzero = async (DVDReadAsyncPrio + status-polling loop, which services
 * g_dvdStreamStatusCallback so a lengthy loading-screen read can detect a
 * disc error while it waits), zero = plain sync (DVDReadPrio, the default).
 * All 3 true 100% (game/StreamBuffer.c, game/ServiceLargeStreamBuffer.c x2), both
 * setters below true 100% too (game/DvdReadMode.c). SetSyncDvdRead (was
 * misnamed SetAsyncDvdRead) forces the plain-sync default; SetDvdReadMode's
 * `useAsync` is a raw passthrough store - every known real caller passes 1
 * (confirmed via direct DOL bytes) to switch to the async+polling path for
 * the duration of its own DVD asset-loading phase, then calls
 * SetSyncDvdRead() afterward to restore the default. See
 * game/DvdReadMode.c's own extern comment for the full resolved evidence. */
void SetSyncDvdRead(void);
void SetDvdReadMode(s32 useAsync);

#endif
