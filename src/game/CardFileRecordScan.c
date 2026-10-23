#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/card.h>
#include <dolphin/dvd.h>
#include <string.h>

#include "game/CardFileRecordScan.h"
#include "game/CardWorkerThread.h"
#include "dolphin/os/OSCache.h"
#include "dolphin/os/OSMutex.h"
#include "dolphin/os/OSSerial.h"

#define TRUNC(n, a) (((n)) & ~((a) - 1))

/**
 * @note Address: 0x800AF6EC
 * @note Size: 0x51C
 * @note Match: 98.65% (fuzzy) 85 (objcmp) 85 (rawdiff) equivalent
 *
 * Card worker job 4: rebuilds the directory cache in `records` (which
 * becomes g_cardWorkerState.records; NULL just clears the cache) from every
 * file on the card whose game and company codes match the current disc.
 * A leftover '~' temp file from an interrupted WriteCardFileByName is
 * renamed into place and its slot rescanned, or deleted if the rename
 * fails. Unlike WriteCardFileByName, a frame whose icon format is NONE
 * shows the image of the next frame that has one (image 0 if none does).
 *
 * NonMatching: register numbering only (the record cursor and base
 * pointers trade r24/r25/r27).
 *
 * Clue: a permuter output reached 10 by passing the comment read's length
 * through an inline CARDRead wrapper as `(end & ~511) & 0xFFFFFFFFFFFFFFFFu`
 * (a no-op 64-bit mask, so not landed; without the mask, 76). A plain
 * wrapper, or the rounding done inside a helper with u32, s32, int, u64 or
 * s64 lengths, stays at 82 or worse.
 */
s32 ScanCardFileRecords(int channel, CardFileRecord *records) {
    CARDFileInfo fileInfo;
    char realName[CARD_FILENAME_MAX + 1];
    char tempName[CARD_FILENAME_MAX + 1];
    DVDDiskID *diskId;
    s32 fileNo;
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
            result = CARDRead(&fileInfo, record->iconData,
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
            result = CARDRead(&fileInfo, record->iconData,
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
