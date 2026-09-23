#include <dolphin/types.h>
#include "game/DvdReadMode.h"

/* g_useAsyncDvdRead (0x8029C054) selects between the DVD read paths
 * ServiceStreamBuffer/ServiceLargeStreamBuffer use (see game/StreamBuffer.c): nonzero
 * selects DVDReadAsyncPrio plus a status-polling loop, zero selects a
 * plain synchronous DVDReadPrio. Async mode lets the polling loop
 * service g_dvdStreamStatusCallback on every iteration while waiting, so
 * a lengthy loading-screen read can detect/report a disc error (tray
 * opened, read failure) that a single blocking read could not. Real
 * callers (game/GameBoot.c, HubTransitionEntry.c, LevelState.c,
 * PicwickState.c, ShopState.c) request the async path via
 * SetDvdReadMode(1) for the duration of their own DVD asset-loading
 * phase, then call SetSyncDvdRead() afterward to restore the
 * plain-sync default. */
extern s32 g_useAsyncDvdRead;

/**
 * @note Address: 0x8012E548
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Forces g_useAsyncDvdRead to 0 (the plain-synchronous DVD read mode).
 */
void SetSyncDvdRead(void) {
    g_useAsyncDvdRead = 0;
}

/**
 * @note Address: 0x8012E554
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Sets g_useAsyncDvdRead to `useAsync` (a raw passthrough store).
 */
void SetDvdReadMode(s32 useAsync) {
    g_useAsyncDvdRead = useAsync;
}
