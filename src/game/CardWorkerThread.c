#include <dolphin/types.h>
#include <dolphin/card.h>
#include <string.h>

#include "game/CardWorkerState.h"
#include "game/CardWorkerThread.h"
#include "game/CardFileRecordScan.h"
#include "dolphin/os/OSCache.h"
#include "dolphin/os/OSMutex.h"
#include "dolphin/os/OSThread.h"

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
