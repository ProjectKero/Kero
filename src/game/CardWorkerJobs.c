#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/card.h>
#include "game/CardWorkerState.h"
#include "game/CardWorkerJobs.h"
#include "game/CardFileRecordScan.h"
#include "game/GetCardXferred.h"


/* Real callees (game/CardFileRecordScan.c) that the worker thread's own
 * opcode 4/8 cases (game/CardWorkerThread.c's CardWorkerThreadMain)
 * delegate to entirely - outside this cluster's own former
 * 0x800AE764-0x800AF1C4 gap, but part of the same card-worker-thread
 * cluster (see include/game/CardWorkerState.h). */

/**
 * @note Address: 0x800AEC74
 * @note Size: 0xB4
 * @note Match: 100% (fuzzy)
 *
 * Submits opcode 8 to the card worker thread (game/CardWorkerThread.c) -
 * delegates entirely to WriteCardFileByName(channel,
 * fileStat, data) (game/CardFileRecordScan.c). Real callers (game/BuildOrRepairSaveRecord.c,
 * game/sweep/sweep_8009B51C.c) always pass the SAME per-entry filename
 * buffer offset (`state+0x4A0`) that SubmitCardReadByNameJob is
 * called with elsewhere for the matching table entry - the
 * write-by-name counterpart of that read.
 */
s32 SubmitCardWriteByNameJob(s32 channel, CARDStat *fileStat, void *data) {
    s32 result;

    OSLockMutex(&g_cardWorkerState.mutex);
    if (g_cardWorkerState.channel != -1) {
        result = g_cardWorkerState.result;
    } else {
        g_cardWorkerState.channel = channel;
        g_cardWorkerState.opcode = 8;
        g_cardWorkerState.arg1 = (s32) fileStat;
        g_cardWorkerState.arg2 = (s32) data;
        g_cardWorkerState.result = -1;
        g_cardWorkerState.xferred = GetCardXferred(channel);
        result = 0;
        OSSignalCond(&g_cardWorkerState.cond);
    }
    OSUnlockMutex(&g_cardWorkerState.mutex);
    return result;
}

/**
 * @note Address: 0x800AED28
 * @note Size: 0xB4
 * @note Match: 100% (fuzzy)
 *
 * Submits opcode 7 to the card worker thread: CARDOpen(channel,
 * fileStat->fileName, ...) followed by a full CARDRead into `buffer`
 * (see game/CardWorkerThread.c's own opcode-7 case).
 */
s32 SubmitCardReadByNameJob(s32 channel, CARDStat *fileStat, void *buffer) {
    s32 result;

    OSLockMutex(&g_cardWorkerState.mutex);
    if (g_cardWorkerState.channel != -1) {
        result = g_cardWorkerState.result;
    } else {
        g_cardWorkerState.channel = channel;
        g_cardWorkerState.opcode = 7;
        g_cardWorkerState.arg1 = (s32) fileStat;
        g_cardWorkerState.arg2 = (s32) buffer;
        g_cardWorkerState.result = -1;
        g_cardWorkerState.xferred = GetCardXferred(channel);
        result = 0;
        OSSignalCond(&g_cardWorkerState.cond);
    }
    OSUnlockMutex(&g_cardWorkerState.mutex);
    return result;
}

/**
 * @note Address: 0x800AEDDC
 * @note Size: 0xB4
 * @note Match: 100% (fuzzy)
 *
 * Submits opcode 6 to the card worker thread: CARDGetStatus+CARDFastOpen
 * by `fileNo` followed by a full CARDRead into `buffer` (see
 * game/CardWorkerThread.c's own opcode-6 case) - the by-index
 * counterpart of SubmitCardReadByNameJob above.
 */
s32 SubmitCardReadByIdJob(s32 channel, s32 fileNo, void *buffer) {
    s32 result;

    OSLockMutex(&g_cardWorkerState.mutex);
    if (g_cardWorkerState.channel != -1) {
        result = g_cardWorkerState.result;
    } else {
        g_cardWorkerState.channel = channel;
        g_cardWorkerState.opcode = 6;
        g_cardWorkerState.arg1 = fileNo;
        g_cardWorkerState.arg2 = (s32) buffer;
        g_cardWorkerState.result = -1;
        g_cardWorkerState.xferred = GetCardXferred(channel);
        result = 0;
        OSSignalCond(&g_cardWorkerState.cond);
    }
    OSUnlockMutex(&g_cardWorkerState.mutex);
    return result;
}

/**
 * @note Address: 0x800AEE90
 * @note Size: 0xAC
 * @note Match: 100% (fuzzy)
 *
 * Submits opcode 5 to the card worker thread: CARDFastDelete(channel,
 * fileNo), then (on success) shifts the game's own 0x5B40-stride
 * save-record array down over the deleted slot and refreshes the cached
 * free-space fields via CARDFreeBlocks (see game/CardWorkerThread.c's
 * own opcode-5 case).
 */
s32 SubmitCardDeleteJob(s32 channel, s32 fileNo) {
    s32 result;

    OSLockMutex(&g_cardWorkerState.mutex);
    if (g_cardWorkerState.channel != -1) {
        result = g_cardWorkerState.result;
    } else {
        g_cardWorkerState.channel = channel;
        g_cardWorkerState.opcode = 5;
        g_cardWorkerState.arg1 = fileNo;
        g_cardWorkerState.arg2 = 0;
        g_cardWorkerState.result = -1;
        g_cardWorkerState.xferred = GetCardXferred(channel);
        result = 0;
        OSSignalCond(&g_cardWorkerState.cond);
    }
    OSUnlockMutex(&g_cardWorkerState.mutex);
    return result;
}

/**
 * @note Address: 0x800AEF3C
 * @note Size: 0xA0
 * @note Match: 100% (fuzzy)
 *
 * Submits opcode 3 to the card worker thread: CARDFormat(channel), then
 * (on success) refreshes the cached free-space fields via CARDFreeBlocks
 * (see game/CardWorkerThread.c's own opcode-3 case).
 */
s32 SubmitCardFormatJob(s32 channel) {
    OSLockMutex(&g_cardWorkerState.mutex);
    if (g_cardWorkerState.channel != -1) {
        channel = g_cardWorkerState.result;
    } else {
        g_cardWorkerState.channel = channel;
        g_cardWorkerState.opcode = 3;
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

/**
 * @note Address: 0x800AEFDC
 * @note Size: 0x9C
 * @note Match: 99.69% (fuzzy)
 *
 * Submits job 4: ScanCardFileRecords(channel, data), rebuilding the
 * directory cache into `data` (CARD_MAX_FILE CardFileRecords). Unlike the
 * read/write jobs it doesn't snapshot GetCardXferred().
 *
 * Residual: the `li` for 0 is scheduled after the one for the opcode.
 * Retail's order comes out byte-exact when a second local carries the 0
 * (`zero = result = 0; ...; arg1 = zero;`), but nothing explains why the
 * source would have that copy, so it isn't used here.
 */
s32 SubmitCardScanRecordsJob(s32 channel, void *data) {
    s32 result;

    OSLockMutex(&g_cardWorkerState.mutex);
    if (g_cardWorkerState.channel != -1) {
        result = g_cardWorkerState.result;
    } else {
        g_cardWorkerState.channel = channel;
        g_cardWorkerState.opcode = 4;
        g_cardWorkerState.arg1 = result = 0;
        g_cardWorkerState.arg2 = (s32) data;
        g_cardWorkerState.result = -1;
        OSSignalCond(&g_cardWorkerState.cond);
    }
    OSUnlockMutex(&g_cardWorkerState.mutex);
    return result;
}

/**
 * @note Address: 0x800AF078
 * @note Size: 0xA0
 * @note Match: 100% (fuzzy)
 *
 * Submits opcode 2 to the card worker thread: CARDUnmount(channel) (see
 * game/CardWorkerThread.c's own opcode-2 case).
 */
s32 SubmitCardUnmountJob(s32 channel) {
    OSLockMutex(&g_cardWorkerState.mutex);
    if (g_cardWorkerState.channel != -1) {
        channel = g_cardWorkerState.result;
    } else {
        g_cardWorkerState.channel = channel;
        g_cardWorkerState.opcode = 2;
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

/**
 * @note Address: 0x800AF118
 * @note Size: 0xAC
 * @note Match: 100% (fuzzy)
 *
 * Submits opcode 1 to the card worker thread: CARDMount(channel,
 * workArea, NULL) followed by CARDGetSectorSize/CARDCheck/CARDFreeBlocks
 * as needed (see game/CardWorkerThread.c's own opcode-1 case). Real
 * callers (game/UpdateSaveCardMountPhase.c, game/sweep/sweep_8009CDCC.c) always call
 * `SubmitCardMountJob(0, state+0x2D49E0)` - channel 0, `workArea` a
 * CARD_WORKAREA_SIZE-class buffer embedded in the save-screen state.
 */
s32 SubmitCardMountJob(s32 channel, void *workArea) {
    s32 result;

    OSLockMutex(&g_cardWorkerState.mutex);
    if (g_cardWorkerState.channel != -1) {
        result = g_cardWorkerState.result;
    } else {
        g_cardWorkerState.channel = channel;
        g_cardWorkerState.opcode = 1;
        g_cardWorkerState.arg1 = 0;
        g_cardWorkerState.arg2 = (s32) workArea;
        g_cardWorkerState.result = -1;
        g_cardWorkerState.xferred = GetCardXferred(channel);
        result = 0;
        OSSignalCond(&g_cardWorkerState.cond);
    }
    OSUnlockMutex(&g_cardWorkerState.mutex);
    return result;
}
