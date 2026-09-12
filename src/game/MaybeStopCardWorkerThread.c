#include <dolphin/types.h>
#include <dolphin/os/OSMutex.h>
#include "game/CardWorkerState.h"

extern u32 MaybeGetCardXferred(s32 channel); /* game/GetCardXferred.c */

/**
 * @note Address: 0x800AE764
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * Submits opcode 9 to the card-worker thread (see
 * include/game/CardWorkerState.h and game/CardWorkerThread.c): if a job
 * is already outstanding, just returns the cached result of the last
 * completed job; otherwise submits opcode 9 (the worker's own "exit"
 * signal - MaybeCardWorkerThreadMain forces the result to 0 and
 * terminates the background thread instead of running a CARD call),
 * caches the current CARDControl.xferred byte count first, and returns
 * 0.
 */
s32 MaybeStopCardWorkerThread(s32 channel) {
    OSLockMutex(&g_cardWorkerState.mutex);
    if (g_cardWorkerState.channel != -1) {
        channel = g_cardWorkerState.result;
    } else {
        g_cardWorkerState.channel = channel;
        g_cardWorkerState.opcode = 9;
        g_cardWorkerState.arg1 = 0;
        g_cardWorkerState.arg2 = 0;
        g_cardWorkerState.result = -1;
        g_cardWorkerState.xferred = MaybeGetCardXferred(channel);
        channel = 0;
        OSSignalCond(&g_cardWorkerState.cond);
    }
    OSUnlockMutex(&g_cardWorkerState.mutex);
    return channel;
}
