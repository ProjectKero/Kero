#include <dolphin/types.h>
#include "game/CardWorkerThread.h"
#include <dolphin/card.h>
#include "game/GetCardXferred.h"
#include "dolphin/os/OSMutex.h"
#include <string.h>
#include "game/CardWorkerState.h"
#include "game/CardFileRecordScan.h"
#include "dolphin/os/OSCache.h"
#include "dolphin/os/OSThread.h"
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include "dolphin/os/OSSerial.h"
#include "game/CardWorkerStateGetters.h"

/* Queues the job unless the worker is busy: 0 when queued, else the
 * busy worker's last result. */
static inline s32 QueueCardWorkerJob(s32 channel, s32 opcode, s32 arg1, s32 arg2) {
    s32 result;

    OSLockMutex(&g_cardWorkerState.mutex);
    if (g_cardWorkerState.channel != -1) {
        result = g_cardWorkerState.result;
    } else {
        g_cardWorkerState.channel = channel;
        g_cardWorkerState.opcode = opcode;
        g_cardWorkerState.arg1 = arg1;
        g_cardWorkerState.arg2 = arg2;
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

/* Empties the card's record list. */
static inline void ClearCardRecords(void) {
    OSLockMutex(&g_cardWorkerState.recordMutex);
    g_cardWorkerState.recordCount = 0;
    OSUnlockMutex(&g_cardWorkerState.recordMutex);
}

static inline s32 MountCard(s32 channel, void *workArea) {
    s32 result;

    ClearCardRecords();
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
    ClearCardRecords();
    return CARDUnmount(channel);
}

static inline s32 FormatCard(s32 channel) {
    s32 result;

    ClearCardRecords();
    g_cardWorkerState.jobSize = CARD_WORKAREA_SIZE;
    result = CARDFormat(channel);
    if (result == CARD_RESULT_READY) {
        result = CARDFreeBlocks(channel, &g_cardWorkerState.freeBytes, &g_cardWorkerState.freeFileCount);
    }
    return result;
}

static inline s32 DeleteCardFile(s32 channel, s32 fileNo) {
    s32 result;
    CardFileRecord *records;
    CardFileRecord *record;

    g_cardWorkerState.jobSize = 0x4000;
    result = CARDFastDelete(channel, fileNo);
    if (result < 0) {
        return result;
    }
    records = g_cardWorkerState.records;
    if (records != NULL) {
        for (record = records; record < g_cardWorkerState.records + g_cardWorkerState.recordCount; record++) {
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

#define TRUNC(n, a) (((n)) & ~((a) - 1))

static inline s32 ReadCardBlock(CARDFileInfo *fileInfo, void *buf, s32 length, s32 offset) {
    return CARDRead(fileInfo, buf, length, offset);
}

/**
 * @note Address: 0x800AFC40
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Returns how many save records the directory cache holds.
 */
s32 GetCardRecordCount(void) {
    return g_cardWorkerState.recordCount;
}

/**
 * @note Address: 0x800AFC18
 * @note Size: 0x28
 * @note Match: 100%
 *
 * The free space on the card in blocks: the free bytes over the sector
 * size cached by the last mount, or 0 before a mount.
 */
s32 GetCardFreeBlockCount(void) {
    u32 divisor = g_cardWorkerState.sectorSize;
    if (divisor != 0) {
        return g_cardWorkerState.freeBytes / divisor;
    }
    return 0;
}

/**
 * @note Address: 0x800AFC08
 * @note Size: 0x10
 * @note Match: 100%
 *
 * How many more files the card's directory has room for, as the last
 * CARDFreeBlocks call left it.
 */
s32 GetCardFreeFileCount(void) {
    return g_cardWorkerState.freeFileCount;
}

/**
 * @note Address: 0x800AF6EC
 * @note Size: 0x51C
 * @note Match: 100%
 *
 * Card worker job 4: rebuilds the directory cache in `records` (which
 * becomes g_cardWorkerState.records; NULL just clears the cache) from every
 * file on the card whose game and company codes match the current disc.
 * A leftover '~' temp file from an interrupted WriteCardFileByName is
 * renamed into place and its slot rescanned, or deleted if the rename
 * fails. Unlike WriteCardFileByName, a frame whose icon format is NONE
 * shows the image of the next frame that has one (image 0 if none does).
 */
s32 ScanCardFileRecords(int channel, CardFileRecord *records) {
    CARDFileInfo fileInfo;
    char realName[CARD_FILENAME_MAX + 1];
    char tempName[CARD_FILENAME_MAX + 1];
    s32 fileNo;
    DVDDiskID *diskId;
    CardFileRecord *record;
    s32 result;
    s32 n;
    s32 i;
    s32 j;
    s32 speed;

    diskId = DVDGetCurrentDiskID();
    result = 0;

    OSLockMutex(&g_cardWorkerState.recordMutex);
    g_cardWorkerState.records = records;
    g_cardWorkerState.recordCount = 0;
    OSUnlockMutex(&g_cardWorkerState.recordMutex);

    if (records == NULL) {
        return 0;
    }
    memset(records, 0, CARD_MAX_FILE * sizeof(CardFileRecord));

    for (fileNo = 0; fileNo < CARD_MAX_FILE; fileNo++) {
        record = &records[g_cardWorkerState.recordCount];

        if (CARDGetStatus(channel, fileNo, &record->stat) < 0) {
            continue;
        }
        if (memcmp(record->stat.gameName, diskId->gameName, sizeof(record->stat.gameName)) != 0) {
            continue;
        }
        if (memcmp(record->stat.company, diskId->company, sizeof(record->stat.company)) != 0) {
            continue;
        }

        if (record->stat.fileName[0] == '~') {
            strncpy(tempName, record->stat.fileName, CARD_FILENAME_MAX);
            tempName[CARD_FILENAME_MAX] = '\0';
            strncpy(realName, tempName + 1, CARD_FILENAME_MAX);
            realName[CARD_FILENAME_MAX] = '\0';
            if (record->stat.commentAddr <= record->stat.length - sizeof(record->comment) &&
                CARDRename(channel, tempName, realName) == CARD_RESULT_READY) {
                fileNo--;
                continue;
            }
            result = CARDFastDelete(channel, fileNo);
            if (result < 0 ||
                (result = CARDFreeBlocks(channel, &g_cardWorkerState.freeBytes, &g_cardWorkerState.freeFileCount)) < 0) {
                return result;
            }
            continue;
        }

        memset(record->comment, 0, sizeof(record->comment));
        if (record->stat.commentAddr <= record->stat.length - sizeof(record->comment)) {
            result = CARDFastOpen(channel, fileNo, &fileInfo);
            if (result < 0) {
                return result;
            }
            result = ReadCardBlock(&fileInfo, record->iconData,
                              ROUND(record->stat.commentAddr + sizeof(record->comment) - TRUNC(record->stat.commentAddr, CARD_READ_SIZE),
                                    CARD_READ_SIZE),
                              TRUNC(record->stat.commentAddr, CARD_READ_SIZE));
            CARDClose(&fileInfo);
            if (result < 0) {
                return result;
            }
            memmove(record->comment, record->iconData + OFFSET(record->stat.commentAddr, CARD_READ_SIZE), sizeof(record->comment));
        }

        if ((record->stat.bannerFormat != 0 || record->stat.iconFormat != 0) && record->stat.offsetData <= record->stat.length &&
            record->stat.iconAddr < record->stat.offsetData) {
            result = CARDFastOpen(channel, fileNo, &fileInfo);
            if (result < 0) {
                return result;
            }
            result = ReadCardBlock(&fileInfo, record->iconData,
                              ROUND(record->stat.offsetData - TRUNC(record->stat.iconAddr, CARD_READ_SIZE), CARD_READ_SIZE),
                              TRUNC(record->stat.iconAddr, CARD_READ_SIZE));
            CARDClose(&fileInfo);
            if (result < 0) {
                return result;
            }
            memmove(record->iconData, record->iconData + OFFSET(record->stat.iconAddr, CARD_READ_SIZE), record->stat.offsetData - record->stat.iconAddr);
            DCFlushRange(record->iconData, record->stat.offsetData - record->stat.iconAddr);

            record->iconCursor = 0;
            n = 0;
            for (i = 0; i < CARD_ICON_MAX; i++, n++) {
                speed = CARDGetIconSpeed(&record->stat, i);
                if (speed == CARD_STAT_SPEED_END) {
                    break;
                }
                record->iconFrameStartTick[n] = record->iconCursor;
                record->iconCursor += speed * 4;
                if (CARDGetIconFormat(&record->stat, i) != CARD_STAT_ICON_NONE) {
                    record->iconFrameImageIndex[n] = i;
                } else {
                    record->iconFrameImageIndex[n] = 0;
                    for (j = i; j < CARD_ICON_MAX; j++) {
                        if (CARDGetIconFormat(&record->stat, j) != CARD_STAT_ICON_NONE) {
                            record->iconFrameImageIndex[n] = j;
                            break;
                        }
                    }
                }
            }

            if (CARDGetIconAnim(&record->stat) == CARD_STAT_ANIM_BOUNCE && i > 2) {
                for (j = i - 2; j > 0; j--) {
                    speed = CARDGetIconSpeed(&record->stat, j);
                    record->iconFrameStartTick[n] = record->iconCursor;
                    record->iconFrameImageIndex[n] = record->iconFrameImageIndex[j];
                    record->iconCursor += speed * 4;
                    n++;
                }
            }
        }

        record->fileNo = fileNo;
        OSLockMutex(&g_cardWorkerState.recordMutex);
        g_cardWorkerState.recordCount++;
        OSUnlockMutex(&g_cardWorkerState.recordMutex);
    }

    return result;
}

/* Both functions build the record's icon animation table: one entry per
 * displayed frame, holding the frame's start tick (`iconCursor` advances by
 * 4 * the frame's CARDGetIconSpeed()) and which icon image it shows. A
 * CARD_STAT_ANIM_BOUNCE icon appends frames count-2 down to 1 in reverse,
 * so a full table is 8 + 6 = 14 entries. */

/**
 * @note Address: 0x800AF1D4
 * @note Size: 0x518
 * @note Match: 100%
 *
 * Card worker job 8: writes `data` to the file named `fileStat->fileName`
 * without ever leaving a truncated file behind. The data goes to a
 * '~'-prefixed temp file first; only once that is written and its status
 * set is the old file deleted and the temp file renamed into place (see
 * ScanCardFileRecords for the recovery side). When a directory cache is
 * loaded, the file's CardFileRecord is updated, or appended if new.
 */
s32 WriteCardFileByName(int channel, CARDStat *fileStat, void *data) {
    char realName[CARD_FILENAME_MAX + 1];
    char tempName[CARD_FILENAME_MAX + 1];
    CARDFileInfo fileInfo;
    s32 fileNo;
    s32 oldFileNo;
    s32 result;
    CardFileRecord *record;
    CardFileRecord *end;
    s32 image;
    s32 n;
    s32 i;
    s32 j;
    s32 speed;

    strncpy(realName, fileStat->fileName, CARD_FILENAME_MAX);
    realName[CARD_FILENAME_MAX] = '\0';
    if (strlen(realName) >= CARD_FILENAME_MAX) {
        return CARD_RESULT_NAMETOOLONG;
    }
    if (realName[0] == '~') {
        return CARD_RESULT_FATAL_ERROR;
    }

    tempName[0] = '~';
    strncpy(tempName + 1, fileStat->fileName, CARD_FILENAME_MAX - 1);
    tempName[CARD_FILENAME_MAX] = '\0';

    oldFileNo = -1;
    if (CARDOpen(channel, realName, &fileInfo) == CARD_RESULT_READY) {
        oldFileNo = fileInfo.fileNo;
        CARDClose(&fileInfo);
    }

    g_cardWorkerState.jobSize = fileStat->length + 0xA000;
    if (oldFileNo >= 0 && oldFileNo < CARD_MAX_FILE) {
        g_cardWorkerState.jobSize += 0x4000;
    }

    result = CARDCreate(channel, tempName, fileStat->length, &fileInfo);
    if (result < 0) {
        return result;
    }
    fileNo = fileInfo.fileNo;
    result = CARDWrite(&fileInfo, data, fileStat->length, 0);
    CARDClose(&fileInfo);
    if (result < 0 || (result = CARDSetStatus(channel, fileNo, fileStat)) < 0) {
        return result;
    }

    if (oldFileNo >= 0 && oldFileNo < CARD_MAX_FILE) {
        result = CARDFastDelete(channel, oldFileNo);
        if (result < 0) {
            return result;
        }
    }

    result = CARDRename(channel, tempName, realName);
    if (result < 0) {
        return result;
    }

    if (g_cardWorkerState.records == NULL) {
        return CARDFreeBlocks(channel, &g_cardWorkerState.freeBytes, &g_cardWorkerState.freeFileCount);
    }

    OSLockMutex(&g_cardWorkerState.recordMutex);
    if (oldFileNo == -1) {
        record = g_cardWorkerState.records + g_cardWorkerState.recordCount;
        g_cardWorkerState.recordCount++;
    } else {
        end = g_cardWorkerState.records + g_cardWorkerState.recordCount;
        for (record = g_cardWorkerState.records; record < end; record++) {
            if (record->fileNo == oldFileNo) {
                break;
            }
        }
        if (record == end) {
            g_cardWorkerState.recordCount++;
        }
    }

    memset(record->comment, 0, sizeof(record->comment));
    if (fileStat->commentAddr <= fileStat->length - sizeof(record->comment)) {
        memmove(record->comment, (u8 *) data + fileStat->commentAddr, sizeof(record->comment));
    }

    record->iconCursor = 0;
    if (fileStat->bannerFormat != 0 || fileStat->iconFormat != 0) {
        memmove(record->iconData, (u8 *) data + fileStat->iconAddr, fileStat->offsetData - fileStat->iconAddr);
        DCFlushRange(record->iconData, fileStat->offsetData - fileStat->iconAddr);

        n = 0;
        for (i = 0, image = 0; i < CARD_ICON_MAX; i++, n++) {
            speed = CARDGetIconSpeed(fileStat, i);
            if (speed == CARD_STAT_SPEED_END) {
                break;
            }
            record->iconFrameStartTick[n] = record->iconCursor;
            record->iconFrameImageIndex[n] = image;
            record->iconCursor += speed * 4;
            if (CARDGetIconFormat(fileStat, image) != CARD_STAT_ICON_NONE) {
                image++;
            }
        }

        if (CARDGetIconAnim(fileStat) == CARD_STAT_ANIM_BOUNCE && i > 2) {
            for (j = i - 2; j > 0; j--) {
                speed = CARDGetIconSpeed(fileStat, j);
                record->iconFrameStartTick[n] = record->iconCursor;
                record->iconFrameImageIndex[n] = record->iconFrameImageIndex[j];
                record->iconCursor += speed * 4;
                n++;
            }
        }
    }

    memcpy(&record->stat, fileStat, sizeof(CARDStat));
    record->fileNo = fileNo;
    OSUnlockMutex(&g_cardWorkerState.recordMutex);
    return CARDFreeBlocks(channel, &g_cardWorkerState.freeBytes, &g_cardWorkerState.freeFileCount);
}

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
    return QueueCardWorkerJob(channel, 1, 0, (s32) workArea);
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
    return QueueCardWorkerJob(channel, 2, 0, 0);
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
s32 SubmitCardScanRecordsJob(s32 channel, CardFileRecord *data) {
    s32 result;
    s32 zero;

    OSLockMutex(&g_cardWorkerState.mutex);
    if (g_cardWorkerState.channel != -1) {
        result = g_cardWorkerState.result;
    } else {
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
    return QueueCardWorkerJob(channel, 3, 0, 0);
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
    return QueueCardWorkerJob(channel, 5, fileNo, 0);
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
    return QueueCardWorkerJob(channel, 6, fileNo, (s32) buffer);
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
s32 SubmitCardReadByNameJob(s32 channel, CARDStat *fileStat, SaveCardFile *buffer) {
    return QueueCardWorkerJob(channel, 7, (s32) fileStat, (s32) buffer);
}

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
s32 SubmitCardWriteByNameJob(s32 channel, CARDStat *fileStat, SaveCardFile *data) {
    return QueueCardWorkerJob(channel, 8, (s32) fileStat, (s32) data);
}

/**
 * @note Address: 0x800AE8A4
 * @note Size: 0x3D0
 * @note Match: 100%
 *
 * The card worker thread: waits until a job is submitted (`channel` != -1),
 * copies its channel/opcode/args, runs it, then stores its result and marks
 * the queue idle again. Job 0 does nothing and reports the previous job's
 * result again; job 9 (StopCardWorkerThread) ends the thread. Jobs 1-3 also
 * clear the directory cache.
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
    return QueueCardWorkerJob(channel, 9, 0, 0);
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
