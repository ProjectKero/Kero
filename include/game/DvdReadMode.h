#ifndef _GAME_DVDREADMODE
#define _GAME_DVDREADMODE

#include <dolphin/types.h>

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
extern BOOL g_useAsyncDvdRead;

void SetSyncDvdRead(void);
void SetDvdReadMode(s32 useAsync);

#endif
