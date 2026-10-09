#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/CardWorkerState.h"
#include "game/DolphinRuntimeState.h"
#include "game/GetCardXferred.h"
#include "game/StopCardWorkerThread.h"
#include "game/CardWorkerThread.h"


/**
 * @note Address: 0x800AE764
 * @note Size: 0xA0
 * @note Match: 100% (fuzzy)
 *
 * Submits opcode 9 to the card-worker thread (see
 * include/game/CardWorkerState.h and game/CardWorkerThread.c): if a job
 * is already outstanding, just returns the cached result of the last
 * completed job; otherwise submits opcode 9 (the worker's own "exit"
 * signal - CardWorkerThreadMain forces the result to 0 and
 * terminates the background thread instead of running a CARD call),
 * caches the current CARDControl.xferred byte count first, and returns
 * 0.
 */
s32 StopCardWorkerThread(s32 channel) {
    OSLockMutex(&g_cardWorkerState.mutex);
    if (g_cardWorkerState.channel != -1) {
        channel = g_cardWorkerState.result;
    } else {
        g_cardWorkerState.channel = channel;
        g_cardWorkerState.opcode = 9;
        g_cardWorkerState.arg1 = 0;
        g_cardWorkerState.arg2 = 0;
        g_cardWorkerState.result = -1;
        g_cardWorkerState.xferred = GetCardXferred(channel);
        channel = 0;
        OSSignalCond(&g_cardWorkerState.cond);
    }
    OSUnlockMutex(&g_cardWorkerState.mutex);
    return channel;
}
