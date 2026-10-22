#include <dolphin/types.h>
#include "game/GetCardWorkerResult.h"
#include "game/CardWorkerThread.h"
#include <dolphin/card.h>
#include "game/CardWorkerJobs.h"
#include "game/GetCardXferred.h"
#include "dolphin/os/OSMutex.h"
#include <string.h>
#include "game/CardWorkerState.h"
#include "game/CardFileRecordScan.h"
#include "dolphin/os/OSCache.h"
#include "dolphin/os/OSThread.h"
#include "game/StopCardWorkerThread.h"
#include "game/GetCardJobSize.h"

/**
 * @note Address: 0x800AF1C4
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Returns g_cardWorkerState.result: the CARD_RESULT_* code of the last
 * completed card-worker job, or -1 while a job is still outstanding.
 */
s32 GetCardWorkerResult(void) {
    return g_cardWorkerState.result;
}

/**
 * @note Address: 0x800AF118
 * @note Size: 0xAC
 * @note Match: 100%
 *
 * Submits opcode 1 to the card worker thread: CARDMount(channel,
 * workArea, NULL) followed by CARDGetSectorSize/CARDCheck/CARDFreeBlocks
 * as needed (see game/CardWorkerThread.c's own opcode-1 case). Real
 * callers (UpdateSaveCardMountPhase, game/SaveSlotSelect.c) always call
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

/**
 * @note Address: 0x800AF078
 * @note Size: 0xA0
 * @note Match: 100%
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
 * @note Address: 0x800AEFDC
 * @note Size: 0x9C
 * @note Match: 100%
 *
 * Submits job 4: ScanCardFileRecords(channel, data), rebuilding the
 * directory cache into `data` (CARD_MAX_FILE CardFileRecords). Unlike the
 * read/write jobs it doesn't snapshot GetCardXferred().
 */
s32 SubmitCardScanRecordsJob(s32 channel, void *data) {
    s32 result;
    s32 zero;

    OSLockMutex(&g_cardWorkerState.mutex);
    if (g_cardWorkerState.channel != -1) {
        result = g_cardWorkerState.result;
    } else {
        /* The separate `zero` reproduces retail's instruction schedule; likely
         * a remnant of a compiled-out debug construct. */
        zero = result = 0;
        g_cardWorkerState.channel = channel;
        g_cardWorkerState.opcode = 4;
        g_cardWorkerState.arg1 = zero;
        g_cardWorkerState.arg2 = (s32) data;
        g_cardWorkerState.result = -1;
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
 * @note Address: 0x800AEDDC
 * @note Size: 0xB4
 * @note Match: 100%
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
 * @note Address: 0x800AED28
 * @note Size: 0xB4
 * @note Match: 100%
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

/* Real callees (game/CardFileRecordScan.c) that the worker thread's own
 * opcode 4/8 cases (game/CardWorkerThread.c's CardWorkerThreadMain)
 * delegate to entirely - outside this cluster's own former
 * 0x800AE764-0x800AF1C4 gap, but part of the same card-worker-thread
 * cluster (see include/game/CardWorkerState.h). */

/**
 * @note Address: 0x800AEC74
 * @note Size: 0xB4
 * @note Match: 100%
 *
 * Submits opcode 8 to the card worker thread (game/CardWorkerThread.c) -
 * delegates entirely to WriteCardFileByName(channel,
 * fileStat, data) (game/CardFileRecordScan.c). Real callers (BuildOrRepairSaveRecord,
 * game/SaveSlotSelect.c) always pass the SAME per-entry filename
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

OSThread g_cardWorkerThread;
CardWorkerState g_cardWorkerState;

static inline s32 MountCard(s32 channel, void *workArea) {
    s32 result;

    OSLockMutex(&g_cardWorkerState.recordMutex);
    g_cardWorkerState.recordCount = 0;
    OSUnlockMutex(&g_cardWorkerState.recordMutex);
    g_cardWorkerState.freeFileCount = 0;
    g_cardWorkerState.freeBytes = 0;
    g_cardWorkerState.jobSize = CARD_WORKAREA_SIZE;
    result = CARDMount(channel, workArea, NULL);
    switch (result) {
        case CARD_RESULT_READY:
        case CARD_RESULT_BROKEN: {
            s32 status = CARDGetSectorSize(channel, &g_cardWorkerState.sectorSize);
            if (status < 0) {
                return status;
            }
            result = CARDCheck(channel);
            break;
        }
        case CARD_RESULT_ENCODING: {
            s32 status = CARDGetSectorSize(channel, &g_cardWorkerState.sectorSize);
            if (status < 0) {
                return status;
            }
            break;
        }
    }
    if (result == CARD_RESULT_READY) {
        result = CARDFreeBlocks(channel, &g_cardWorkerState.freeBytes, &g_cardWorkerState.freeFileCount);
    }
    return result;
}

static inline s32 UnmountCard(s32 channel) {
    OSLockMutex(&g_cardWorkerState.recordMutex);
    g_cardWorkerState.recordCount = 0;
    OSUnlockMutex(&g_cardWorkerState.recordMutex);
    return CARDUnmount(channel);
}

static inline s32 FormatCard(s32 channel) {
    s32 result;

    OSLockMutex(&g_cardWorkerState.recordMutex);
    g_cardWorkerState.recordCount = 0;
    OSUnlockMutex(&g_cardWorkerState.recordMutex);
    g_cardWorkerState.jobSize = CARD_WORKAREA_SIZE;
    result = CARDFormat(channel);
    if (result == CARD_RESULT_READY) {
        result = CARDFreeBlocks(channel, &g_cardWorkerState.freeBytes, &g_cardWorkerState.freeFileCount);
    }
    return result;
}

static inline s32 DeleteCardFile(s32 channel, s32 fileNo) {
    CardFileRecord *record;
    s32 result;

    g_cardWorkerState.jobSize = 0x4000;
    result = CARDFastDelete(channel, fileNo);
    if (result < 0) {
        return result;
    }
    record = g_cardWorkerState.records;
    if (record != NULL) {
        for (; record < g_cardWorkerState.records + g_cardWorkerState.recordCount; record++) {
            if (record->fileNo == fileNo) {
                OSLockMutex(&g_cardWorkerState.recordMutex);
                memmove(record, record + 1,
                        (u8 *) (g_cardWorkerState.records + g_cardWorkerState.recordCount) - (u8 *) (record + 1));
                g_cardWorkerState.recordCount--;
                DCStoreRange(record, (u8 *) (g_cardWorkerState.records + g_cardWorkerState.recordCount) - (u8 *) record);
                OSUnlockMutex(&g_cardWorkerState.recordMutex);
            }
        }
    }
    return CARDFreeBlocks(channel, &g_cardWorkerState.freeBytes, &g_cardWorkerState.freeFileCount);
}

static inline s32 ReadCardFileById(s32 channel, s32 fileNo, void *buffer) {
    CARDStat stat;
    CARDFileInfo fileInfo;
    s32 result;

    result = CARDGetStatus(channel, fileNo, &stat);
    if (result < 0) {
        return result;
    }
    result = CARDFastOpen(channel, fileNo, &fileInfo);
    if (result < 0) {
        return result;
    }
    g_cardWorkerState.jobSize = stat.length;
    result = CARDRead(&fileInfo, buffer, stat.length, 0);
    CARDClose(&fileInfo);
    return result;
}

static inline s32 ReadCardFileByName(s32 channel, CARDStat *fileStat, void *buffer) {
    CARDFileInfo fileInfo;
    s32 result;

    result = CARDOpen(channel, fileStat->fileName, &fileInfo);
    if (result < 0) {
        return result;
    }
    g_cardWorkerState.jobSize = fileStat->length;
    result = CARDRead(&fileInfo, buffer, fileStat->length, 0);
    CARDClose(&fileInfo);
    return result;
}

/**
 * @note Address: 0x800AE8A4
 * @note Size: 0x3D0
 * @note Match: 99.69% (fuzzy) 15 (objcmp) 15 (rawdiff) equivalent
 *
 * The card worker thread: waits until a job is submitted (`channel` != -1),
 * copies its channel/opcode/args, runs it, then stores its result and marks
 * the queue idle again. Job 0 does nothing and reports the previous job's
 * result again; job 9 (StopCardWorkerThread) ends the thread. Jobs 1-3 also
 * clear the directory cache.
 *
 * Residual: callee-saved register assignment only (arg1 and the hoisted
 * &sectorSize trade registers).
 *
 * NonMatching: register numbering only (the job cursor and queue pointers trade r24/r26).
 *
 * Tried without gain: `channel` (retail r26) and the hoisted
 * `&g_cardWorkerState.mutex` (retail r24) swap. `channel` first, last or
 * after `opcode`, `exit` first, a named mutex local first or last: all 15;
 * `s32 channel` 209; reversed declarations 28.
 */
void *CardWorkerThreadMain(void *arg) {
    s32 arg1;
    s32 arg2;
    int channel;
    s32 opcode;
    s32 result;
    BOOL exit;

    exit = FALSE;
    while (!exit) {
        OSLockMutex(&g_cardWorkerState.mutex);
        while (g_cardWorkerState.channel == -1) {
            OSWaitCond(&g_cardWorkerState.cond, &g_cardWorkerState.mutex);
        }
        channel = g_cardWorkerState.channel;
        opcode = g_cardWorkerState.opcode;
        arg1 = g_cardWorkerState.arg1;
        arg2 = g_cardWorkerState.arg2;
        OSUnlockMutex(&g_cardWorkerState.mutex);

        switch (opcode) {
            case 0:
                break;
            case 1:
                result = MountCard(channel, (void *) arg2);
                break;
            case 2:
                result = UnmountCard(channel);
                break;
            case 3:
                result = FormatCard(channel);
                break;
            case 4:
                result = ScanCardFileRecords(channel, (CardFileRecord *) arg2);
                break;
            case 5:
                result = DeleteCardFile(channel, arg1);
                break;
            case 6:
                result = ReadCardFileById(channel, arg1, (void *) arg2);
                break;
            case 7:
                result = ReadCardFileByName(channel, (CARDStat *) arg1, (void *) arg2);
                break;
            case 8:
                result = WriteCardFileByName(channel, (CARDStat *) arg1, (void *) arg2);
                break;
            case 9:
                result = 0;
                exit = TRUE;
                break;
        }

        OSLockMutex(&g_cardWorkerState.mutex);
        g_cardWorkerState.result = result;
        g_cardWorkerState.channel = -1;
        OSUnlockMutex(&g_cardWorkerState.mutex);
    }
    return NULL;
}

/**
 * @note Address: 0x800AE804
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * Initializes g_cardWorkerState's 2 mutexes and its cond, then creates
 * and resumes the background card-job worker thread (g_cardWorkerThread,
 * running CardWorkerThreadMain below). Real callers:
 * InitSaveScreenState and SaveSlotSelectState both
 * start it on the top of SaveSlotSelectState.workerStack (0x1000 bytes,
 * priority 0x12) right after the save-screen state's own post-memset
 * block init.
 */
s32 StartCardWorkerThread(u8 *stackBase, u32 stackSize, OSPriority priority) {
    OSInitMutex(&g_cardWorkerState.mutex);
    OSInitMutex(&g_cardWorkerState.recordMutex);
    OSInitCond(&g_cardWorkerState.cond);
    OSCreateThread(&g_cardWorkerThread, CardWorkerThreadMain, NULL, stackBase, stackSize, priority, 1);
    return OSResumeThread(&g_cardWorkerThread);
}

/**
 * @note Address: 0x800AE764
 * @note Size: 0xA0
 * @note Match: 100%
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

/**
 * @note Address: 0x800AE754
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Returns the size of the pending card job (see CardWorkerState.jobSize).
 */
s32 GetCardJobSize(void) {
    return g_cardWorkerState.jobSize;
}
