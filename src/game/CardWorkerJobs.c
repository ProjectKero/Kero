#include <dolphin/types.h>
#include <dolphin/os/OSMutex.h>
#include <dolphin/card.h>
#include "game/CardWorkerState.h"
#include "game/CardWorkerJobs.h"

extern u32 MaybeGetCardXferred(s32 channel); /* game/GetCardXferred.c */

/* Real callees (game/CardFileRecordScan.c) that the worker thread's own
 * opcode 4/8 cases (game/CardWorkerThread.c's MaybeCardWorkerThreadMain)
 * delegate to entirely - outside this cluster's own former
 * 0x800AE764-0x800AF1C4 gap, but part of the same card-worker-thread
 * cluster (see include/game/CardWorkerState.h). */
extern s32 MaybeScanCardFileRecords(s32 channel, void *data);
extern s32 MaybeWriteCardFileByName(s32 channel, CARDStat *fileStat, void *data);

/**
 * @note Address: 0x800AEC74
 * @note Size: 0xB4
 * @note Match: 100%
 *
 * Submits opcode 8 to the card worker thread (game/CardWorkerThread.c) -
 * delegates entirely to MaybeWriteCardFileByName(channel,
 * fileStat, data) (game/CardFileRecordScan.c). Real callers (game/fn_8009E46C.c,
 * game/sweep/sweep_8009B51C.c) always pass the SAME per-entry filename
 * buffer offset (`state+0x4A0`) that MaybeSubmitCardReadByNameJob is
 * called with elsewhere for the matching table entry - the
 * write-by-name counterpart of that read.
 */
s32 MaybeSubmitCardWriteByNameJob(s32 channel, CARDStat *fileStat, void *data) {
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
        g_cardWorkerState.xferred = MaybeGetCardXferred(channel);
        result = 0;
        OSSignalCond(&g_cardWorkerState.cond);
    }
    OSUnlockMutex(&g_cardWorkerState.mutex);
    return result;
}

/**
 * @note Address: 0x800AED28
 * @note Size: 0xB4
 * @note Match: 100%
 *
 * Submits opcode 7 to the card worker thread: CARDOpen(channel,
 * fileStat->fileName, ...) followed by a full CARDRead into `buffer`
 * (see game/CardWorkerThread.c's own opcode-7 case).
 */
s32 MaybeSubmitCardReadByNameJob(s32 channel, CARDStat *fileStat, void *buffer) {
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
        g_cardWorkerState.xferred = MaybeGetCardXferred(channel);
        result = 0;
        OSSignalCond(&g_cardWorkerState.cond);
    }
    OSUnlockMutex(&g_cardWorkerState.mutex);
    return result;
}

/**
 * @note Address: 0x800AEDDC
 * @note Size: 0xB4
 * @note Match: 100%
 *
 * Submits opcode 6 to the card worker thread: CARDGetStatus+CARDFastOpen
 * by `fileNo` followed by a full CARDRead into `buffer` (see
 * game/CardWorkerThread.c's own opcode-6 case) - the by-index
 * counterpart of MaybeSubmitCardReadByNameJob above.
 */
s32 MaybeSubmitCardReadByIdJob(s32 channel, s32 fileNo, void *buffer) {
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
        g_cardWorkerState.xferred = MaybeGetCardXferred(channel);
        result = 0;
        OSSignalCond(&g_cardWorkerState.cond);
    }
    OSUnlockMutex(&g_cardWorkerState.mutex);
    return result;
}

/**
 * @note Address: 0x800AEE90
 * @note Size: 0xAC
 * @note Match: 100%
 *
 * Submits opcode 5 to the card worker thread: CARDFastDelete(channel,
 * fileNo), then (on success) shifts the game's own 0x5B40-stride
 * save-record array down over the deleted slot and refreshes the cached
 * free-space fields via CARDFreeBlocks (see game/CardWorkerThread.c's
 * own opcode-5 case).
 */
s32 MaybeSubmitCardDeleteJob(s32 channel, s32 fileNo) {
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
        g_cardWorkerState.xferred = MaybeGetCardXferred(channel);
        result = 0;
        OSSignalCond(&g_cardWorkerState.cond);
    }
    OSUnlockMutex(&g_cardWorkerState.mutex);
    return result;
}

/**
 * @note Address: 0x800AEF3C
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * Submits opcode 3 to the card worker thread: CARDFormat(channel), then
 * (on success) refreshes the cached free-space fields via CARDFreeBlocks
 * (see game/CardWorkerThread.c's own opcode-3 case).
 */
s32 MaybeSubmitCardFormatJob(s32 channel) {
    OSLockMutex(&g_cardWorkerState.mutex);
    if (g_cardWorkerState.channel != -1) {
        channel = g_cardWorkerState.result;
    } else {
        g_cardWorkerState.channel = channel;
        g_cardWorkerState.opcode = 3;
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

/**
 * @note Address: 0x800AEFDC
 * @note Size: 0x9C
 * @note Match: 84%
 *
 * Submits opcode 4 to the card worker thread - delegates entirely to
 * MaybeScanCardFileRecords(channel, data) (game/CardFileRecordScan.c).
 * Despite this wrapper's former name (MaybeSubmitCardWriteJob) - a guess
 * made before MaybeScanCardFileRecords's own real body was recovered -
 * opcode 4 does not write a card file at all: it (re)scans the whole
 * CARD directory into `data` (the caller's own CARD_MAX_FILE-sized
 * record-cache buffer) and rebuilds g_cardWorkerState.records from
 * scratch. Unlike every other wrapper in this file, this one does NOT
 * cache MaybeGetCardXferred() before signaling - consistent with a
 * directory scan having no single in-flight byte-transfer count to
 * snapshot, unlike an actual read/write job.
 *
 * Real logic 100% confirmed - a genuine register-count tie, not a
 * logic gap (152/156 bytes present, 3 words differ). Retail keeps
 * `channel`, `data` and the local "submitted" result in 3
 * separate registers (r29/r30/r31) for the whole function; every other
 * wrapper in this file has a MaybeGetCardXferred() call between storing
 * its 2nd argument and setting the result to 0, and MWCC coalesces the
 * 2nd argument's now-dead register into the result there - this is the
 * one wrapper with no such call, and no C shape tried (separate
 * `result` local, declared with/without an initializer, assigned at
 * different points in the block) reproduces retail's non-coalesced
 * 3-register allocation instead of collapsing to 2.
 */
s32 MaybeSubmitCardScanRecordsJob(s32 channel, void *data) {
    s32 result;

    OSLockMutex(&g_cardWorkerState.mutex);
    if (g_cardWorkerState.channel != -1) {
        result = g_cardWorkerState.result;
    } else {
        g_cardWorkerState.channel = channel;
        g_cardWorkerState.opcode = 4;
        g_cardWorkerState.arg1 = 0;
        g_cardWorkerState.arg2 = (s32) data;
        g_cardWorkerState.result = -1;
        result = 0;
        OSSignalCond(&g_cardWorkerState.cond);
    }
    OSUnlockMutex(&g_cardWorkerState.mutex);
    return result;
}

/**
 * @note Address: 0x800AF078
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * Submits opcode 2 to the card worker thread: CARDUnmount(channel) (see
 * game/CardWorkerThread.c's own opcode-2 case).
 */
s32 MaybeSubmitCardUnmountJob(s32 channel) {
    OSLockMutex(&g_cardWorkerState.mutex);
    if (g_cardWorkerState.channel != -1) {
        channel = g_cardWorkerState.result;
    } else {
        g_cardWorkerState.channel = channel;
        g_cardWorkerState.opcode = 2;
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

/**
 * @note Address: 0x800AF118
 * @note Size: 0xAC
 * @note Match: 100%
 *
 * Submits opcode 1 to the card worker thread: CARDMount(channel,
 * workArea, NULL) followed by CARDGetSectorSize/CARDCheck/CARDFreeBlocks
 * as needed (see game/CardWorkerThread.c's own opcode-1 case). Real
 * callers (game/fn_8009EC90.c, game/sweep/sweep_8009CDCC.c) always call
 * `MaybeSubmitCardMountJob(0, state+0x2D49E0)` - channel 0, `workArea` a
 * CARD_WORKAREA_SIZE-class buffer embedded in the save-screen state.
 */
s32 MaybeSubmitCardMountJob(s32 channel, CARDMemoryCard *workArea) {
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
        g_cardWorkerState.xferred = MaybeGetCardXferred(channel);
        result = 0;
        OSSignalCond(&g_cardWorkerState.cond);
    }
    OSUnlockMutex(&g_cardWorkerState.mutex);
    return result;
}
