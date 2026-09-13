#include <dolphin/types.h>
#include <dolphin/os/OSMutex.h>
#include <dolphin/os/OSCache.h>
#include <dolphin/card.h>
#include <dolphin/dvd.h>
#include <string.h>
#include "game/CardWorkerState.h"
#include "game/CardFileRecordScan.h"

/* Real per-CARD-file cache entry g_cardWorkerState.records/recordCount
 * (see include/game/CardWorkerState.h's own top comment) indexes over -
 * both functions below are its only 2 writers. Confirmed size 0x5B40
 * (the same stride game/CardWorkerThread.c's opcode-5 DELETE case and
 * game/fn_8009E0C4.c/game/fn_8009E96C.c's save-magic scans already use
 * as a raw literal).
 *
 * `statBytes` mirrors CARDStat's own real layout (see dolphin/card.h)
 * but is only 0x6C bytes - retail's own memcpy into this field always
 * copies `sizeof(CARDStat) - 4`, deliberately excluding CARDStat's
 * trailing `reserved_6C` field so `iconCursor` below can reuse that same
 * 4 bytes for this record's own bookkeeping instead. Cast to CARDStat*
 * to read/write named fields.
 *
 * `iconFrameStartTick`/`iconFrameImageIndex` are a real 14-entry (not
 * 8-entry - CARD_ICON_MAX is the SDK's own per-image limit, not the
 * animation's total displayed-frame count) parallel-array icon
 * animation table: up to CARD_ICON_MAX (8) forward frames from
 * CARDGetIconSpeed()/CARDGetIconFormat(), plus up to CARD_ICON_MAX - 2
 * (6) more mirrored frames appended when CARDGetIconAnim() is
 * CARD_STAT_ANIM_BOUNCE (see the icon-table-building comment above
 * MaybeWriteCardFileByName below) -
 * 8 + 6 = 14, matching this field's real confirmed size (0x5AEC-0x5AB4
 * and 0x5B24-0x5AEC both equal 0x38 = 14 s32 entries). `iconCursor`
 * accumulates by `CARDGetIconSpeed(...) * 4` per forward frame (a
 * duration-tick accumulator, not a byte offset - no icon pixel data is
 * ever read back out of this table) - each entry's "start tick" doubles
 * as that frame's cumulative duration marker for whatever's driving the
 * save-select icon animation, and `iconFrameImageIndex` says which of
 * the CARDGetIconFormat()-described unique decoded images to show for
 * that frame (multiple consecutive display frames can share one
 * underlying image - a genuine SDK-level animation compression, not a
 * Kero invention). This exact interpretation of "tick accumulator" vs.
 * "byte offset" is inferred from the *4 stride and the SPEED_FAST/
 * MIDDLE/SLOW value semantics, not independently verified against
 * hardware. Bytes 0x5B24-0x5B40 are never written by either function
 * below.
 */
typedef struct CardFileRecord {
    u8 iconData[0x5A00];  /* +0x0000: banner+icon raw pixel/palette bytes read directly off the card, from
                            * CARDStat.iconAddr through CARDStat.offsetData - see MaybeScanCardFileRecords */
    u8 comment[0x40];      /* +0x5A00: this file's 64-byte CARD comment, copied out of iconData at
                             * CARDStat.commentAddr */
    s32 fileNo;              /* +0x5A40: this file's CARD directory index (0 to CARD_MAX_FILE - 1) */
    u8 statBytes[0x6C];       /* +0x5A44: CARDStat snapshot, truncated - see top comment */
    s32 iconCursor;            /* +0x5AB0: reuses CARDStat's own trailing reserved_6C slot - see top comment */
    s32 iconFrameStartTick[14];  /* +0x5AB4 */
    s32 iconFrameImageIndex[14]; /* +0x5AEC */
    u8 unk5B24[0x1C];              /* +0x5B24: not written by either function below */
} CardFileRecord;

/* Both functions below build the same icon animation table
 * (`iconCursor`/`iconFrameStartTick`/`iconFrameImageIndex`) from a
 * CARDStat's own CARDGetIconSpeed()/CARDGetIconFormat()/CARDGetIconAnim()
 * fields, each with its OWN inlined copy in retail (a confirmed real
 * retail duplication, not a compiler inlining artifact - see
 * kero_branch_duplication_pattern memory), so it's duplicated here too
 * rather than factored into a shared call (a real call would drop
 * register pressure across the call boundary retail doesn't have,
 * regressing the match further).
 *
 * Forward pass: walks display frames 0..CARD_ICON_MAX-1, stopping at the
 * first CARD_STAT_SPEED_END (0) speed code. Each forward frame records
 * the current `iconCursor` tick and its unique-image index (frame N's
 * image index only advances past the previous frame's when
 * CARDGetIconFormat() at that index is non-NONE - consecutive frames
 * with a NONE format share the prior frame's already-decoded image).
 *
 * Bounce pass (CARDGetIconAnim() == CARD_STAT_ANIM_BOUNCE, needs more
 * than 2 forward frames): appends `frameCount - 2` more entries mirroring
 * frames `frameCount - 2` down to `1` (excluding both endpoints so the
 * turnaround doesn't hold a frame for 2 consecutive ticks), continuing
 * the SAME `iconCursor` tick accumulation. */

/**
 * @note Address: 0x800AF1D4
 * @note Size: 0x518
 *
 * Worker-thread callee for job opcode 8 (game/CardWorkerThread.c's own
 * MaybeCardWorkerThreadMain, submitted by
 * MaybeSubmitCardWriteByNameJob) - writes `data` to the CARD file named
 * `fileStat->fileName`, using a "write to a temp backup name, then
 * delete-and-rename" scheme so a card pull mid-write can never leave the
 * real file truncated: any existing file with the target name is looked
 * up (but not deleted yet), the new data is written to a '~'-prefixed
 * temp file, the OLD file is only deleted once the new one is confirmed
 * written and stat'd, and finally the temp file is renamed to the real
 * name. MaybeScanCardFileRecords (fn_800AF6EC, opcode 4's own callee) is
 * this scheme's recovery half - it looks for leftover '~' files left
 * behind by an interrupted write and either finishes the rename or
 * deletes them.
 *
 * On success (and once g_cardWorkerState.records has been populated by a
 * prior MaybeScanCardFileRecords call), also updates - or appends - this
 * file's own in-memory CardFileRecord: copies the comment out of `data`,
 * copies `fileStat` itself (see CardFileRecord's own top comment for why
 * only 0x6C of its 0x70 bytes), rebuilds the icon animation table (see
 * the inline comment above that block) when `fileStat` describes a
 * banner or icon, and records the new CARDStat's own real fileNo.
 *
 * Real logic and every CARD call/struct offset independently confirmed
 * (CARDStat/CARDFileInfo field offsets against dolphin/card.h's own real
 * struct layout, CARD_RESULT_NAMETOOLONG/CARD_RESULT_FATAL_ERROR against
 * dolphin/card.h's own real result codes) - see this file's own m2c-fed
 * first pass and CardFileRecord's top comment for the reasoning chain.
 *
 * NonMatching, ~54% fuzzy match. Control flow, every branch condition and
 * every CARD call/argument line up with retail one-for-one (cross-checked
 * against the retail disasm instruction-by-instruction, not just m2c's
 * guess) - the residual is register allocation and instruction selection
 * (retail keeps noticeably more values live across this function - a
 * 16-register stmw prologue vs this port's 7 - most visible in the
 * existing-record search loop and the icon-table block), not a logic
 * gap. Not chased further given the size (~330 real instructions across
 * this pair) - a genuine target for a future permuter/register-tiebreak
 * pass.
 */
s32 MaybeWriteCardFileByName(s32 channel, CARDStat *fileStat, void *data) {
    char realName[CARD_FILENAME_MAX + 1];
    char tempName[CARD_FILENAME_MAX + 1];
    s32 oldFileNo;
    CARDFileInfo fileInfo;
    s32 result;
    CardFileRecord *record;
    CardFileRecord *end;
    s32 frameCount;
    s32 uniqueIndex;
    s32 speed;
    s32 reverseCount;
    s32 srcIndex;
    s32 destIndex;
    s32 i;

    strncpy(realName, fileStat->fileName, CARD_FILENAME_MAX);
    realName[CARD_FILENAME_MAX] = 0;
    if (strlen(realName) >= CARD_FILENAME_MAX) {
        return CARD_RESULT_NAMETOOLONG;
    }
    if ((u8) realName[0] == '~') {
        return CARD_RESULT_FATAL_ERROR;
    }

    tempName[0] = '~';
    strncpy(tempName + 1, fileStat->fileName, CARD_FILENAME_MAX - 1);
    tempName[CARD_FILENAME_MAX] = 0;

    oldFileNo = -1;
    if (CARDOpen(channel, realName, &fileInfo) == 0) {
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

    result = CARDWrite(&fileInfo, data, (s32) fileStat->length, 0);
    CARDClose(&fileInfo);
    if (result < 0) {
        return result;
    }
    result = CARDSetStatus(channel, fileInfo.fileNo, fileStat);
    if (result < 0) {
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
        return CARDFreeBlocks(channel, &g_cardWorkerState.freeBytes, &g_cardWorkerState.freeBlockCount);
    }

    OSLockMutex(&g_cardWorkerState.recordMutex);
    if (oldFileNo == -1) {
        record = (CardFileRecord *) g_cardWorkerState.records + g_cardWorkerState.recordCount;
        g_cardWorkerState.recordCount += 1;
    } else {
        end = (CardFileRecord *) g_cardWorkerState.records + g_cardWorkerState.recordCount;
        record = (CardFileRecord *) g_cardWorkerState.records;
        while (record < end && record->fileNo != oldFileNo) {
            record += 1;
        }
        if (record == end) {
            g_cardWorkerState.recordCount += 1;
        }
    }

    memset(record->comment, 0, sizeof(record->comment));
    if (fileStat->commentAddr <= fileStat->length - 0x40) {
        memmove(record->comment, (u8 *) data + fileStat->commentAddr, sizeof(record->comment));
    }

    record->iconCursor = 0;
    if (fileStat->bannerFormat != 0 || fileStat->iconFormat != 0) {
        memmove(record->iconData, (u8 *) data + fileStat->iconAddr, fileStat->offsetData - fileStat->iconAddr);
        DCFlushRange(record->iconData, fileStat->offsetData - fileStat->iconAddr);

        uniqueIndex = 0;
        for (frameCount = 0; frameCount < CARD_ICON_MAX; frameCount++) {
            speed = CARDGetIconSpeed(fileStat, frameCount);
            if (speed == CARD_STAT_SPEED_END) {
                break;
            }
            record->iconFrameStartTick[frameCount] = record->iconCursor;
            record->iconFrameImageIndex[frameCount] = uniqueIndex;
            record->iconCursor += speed * 4;
            if (CARDGetIconFormat(fileStat, uniqueIndex) != CARD_STAT_ICON_NONE) {
                uniqueIndex += 1;
            }
        }

        if (CARDGetIconAnim(fileStat) == CARD_STAT_ANIM_BOUNCE && frameCount > 2) {
            reverseCount = frameCount - 2;
            destIndex = frameCount;
            srcIndex = frameCount - 2;
            for (i = 0; i < reverseCount; i++) {
                record->iconFrameStartTick[destIndex] = record->iconCursor;
                record->iconFrameImageIndex[destIndex] = record->iconFrameImageIndex[srcIndex];
                record->iconCursor += CARDGetIconSpeed(fileStat, srcIndex) * 4;
                destIndex += 1;
                srcIndex -= 1;
            }
        }
    }

    memcpy(record->statBytes, fileStat, sizeof(record->statBytes));
    record->fileNo = fileInfo.fileNo;
    OSUnlockMutex(&g_cardWorkerState.recordMutex);
    return CARDFreeBlocks(channel, &g_cardWorkerState.freeBytes, &g_cardWorkerState.freeBlockCount);
}

/**
 * @note Address: 0x800AF6EC
 * @note Size: 0x51C
 *
 * Worker-thread callee for job opcode 4 - despite its submit-side
 * wrapper's former name (MaybeSubmitCardWriteJob, see
 * game/CardWorkerJobs.c), this does NOT write a card file at all: it
 * (re)builds the WHOLE g_cardWorkerState.records cache from scratch by
 * scanning every one of the CARD_MAX_FILE (127) directory slots on
 * `channel`, keeping only entries that match the current disc's own
 * DVDGetCurrentDiskID() game/company ID. `data` becomes the new
 * g_cardWorkerState.records backing buffer directly (real callers -
 * game/fn_8009EBB4.c, game/sweep/sweep_8009CCE8.c - pass their own
 * embedded CARD_MAX_FILE-sized array, `state+0x520`); passing NULL just
 * clears the cache without scanning.
 *
 * Also doubles as MaybeWriteCardFileByName's own recovery half: a file
 * whose name still starts with '~' is a leftover temp file from an
 * interrupted write (see that function's own top comment) - if its
 * would-be real name (the same name with the '~' stripped) round-trips
 * through a CARDRename, the write is completed retroactively and this
 * same slot is rescanned (the loop index is stepped back one); otherwise
 * the orphaned temp file is deleted outright via CARDFastDelete.
 *
 * Every kept entry gets the same comment/CARDStat/icon-table population
 * MaybeWriteCardFileByName performs (its own inlined copy - see the
 * comment above that function's own icon-table block), except
 * the comment and icon source bytes are read fresh off the card
 * (CARDRead into this record's own `iconData` scratch space) rather than
 * out of an in-memory write buffer, since there's no in-flight `data`
 * argument to read from here.
 *
 * Real logic and every CARD call/struct offset independently confirmed
 * the same way as MaybeWriteCardFileByName (see that function's own
 * comment).
 *
 * NonMatching, ~37% fuzzy match - same register-allocation-residual
 * class as MaybeWriteCardFileByName (see that function's own comment),
 * compounded by this function's own extra loop (up to CARD_MAX_FILE
 * directory slots) giving retail even more live state to keep across a
 * bigger span. Real logic, every branch condition and every CARD call/
 * argument confirmed instruction-by-instruction against the retail
 * disasm; not chased for byte-level residual given the size.
 */
s32 MaybeScanCardFileRecords(s32 channel, void *data) {
    DVDDiskID *diskId;
    CardFileRecord *record;
    CardFileRecord *records;
    CARDFileInfo fileInfo;
    CARDStat *stat;
    char realName[CARD_FILENAME_MAX + 1];
    char tempName[CARD_FILENAME_MAX + 1];
    s32 fileNo;
    s32 result;
    s32 frameCount;
    s32 uniqueIndex;
    s32 speed;
    s32 reverseCount;
    s32 srcIndex;
    s32 destIndex;
    s32 i;

    result = 0;
    diskId = DVDGetCurrentDiskID();

    OSLockMutex(&g_cardWorkerState.recordMutex);
    g_cardWorkerState.records = data;
    g_cardWorkerState.recordCount = 0;
    OSUnlockMutex(&g_cardWorkerState.recordMutex);

    if (data == NULL) {
        return 0;
    }
    memset(data, 0, CARD_MAX_FILE * sizeof(CardFileRecord));
    records = (CardFileRecord *) data;

    for (fileNo = 0; fileNo < CARD_MAX_FILE; fileNo++) {
        record = records + g_cardWorkerState.recordCount;
        stat = (CARDStat *) record->statBytes;

        if (CARDGetStatus(channel, fileNo, stat) < 0 || memcmp(stat->gameName, diskId->game_name, 4) != 0 ||
            memcmp(stat->company, diskId->company, 2) != 0) {
            continue;
        }

        if ((u8) stat->fileName[0] == '~') {
            strncpy(tempName, stat->fileName, CARD_FILENAME_MAX);
            tempName[CARD_FILENAME_MAX] = 0;
            strncpy(realName, tempName + 1, CARD_FILENAME_MAX);
            realName[CARD_FILENAME_MAX] = 0;
            if (stat->commentAddr <= stat->length - 0x40 && CARDRename(channel, tempName, realName) == 0) {
                fileNo -= 1;
                continue;
            }
            result = CARDFastDelete(channel, fileNo);
            if (result < 0) {
                return result;
            }
            result = CARDFreeBlocks(channel, &g_cardWorkerState.freeBytes, &g_cardWorkerState.freeBlockCount);
            if (result < 0) {
                return result;
            }
            continue;
        }

        memset(record->comment, 0, sizeof(record->comment));
        if (stat->commentAddr <= stat->length - 0x40) {
            u32 sectorBase = stat->commentAddr & ~0x1FF;
            u32 sectorLen = (stat->commentAddr + 0x40 - sectorBase + 0x1FF) & ~0x1FF;

            result = CARDFastOpen(channel, fileNo, &fileInfo);
            if (result < 0) {
                return result;
            }
            result = CARDRead(&fileInfo, record->iconData, sectorLen, sectorBase);
            CARDClose(&fileInfo);
            if (result < 0) {
                return result;
            }
            memmove(record->comment, record->iconData + (stat->commentAddr & 0x1FF), sizeof(record->comment));
        }

        if ((stat->bannerFormat != 0 || stat->iconFormat != 0) && stat->offsetData <= (u32) stat->length &&
            stat->iconAddr < stat->offsetData) {
            u32 sectorBase = stat->iconAddr & ~0x1FF;
            u32 sectorLen = (stat->offsetData - sectorBase + 0x1FF) & ~0x1FF;

            result = CARDFastOpen(channel, fileNo, &fileInfo);
            if (result < 0) {
                return result;
            }
            result = CARDRead(&fileInfo, record->iconData, sectorLen, sectorBase);
            CARDClose(&fileInfo);
            if (result < 0) {
                return result;
            }
            memmove(record->iconData, record->iconData + (stat->iconAddr & 0x1FF), stat->offsetData - stat->iconAddr);
            DCFlushRange(record->iconData, stat->offsetData - stat->iconAddr);

            record->iconCursor = 0;
            uniqueIndex = 0;
            for (frameCount = 0; frameCount < CARD_ICON_MAX; frameCount++) {
                speed = CARDGetIconSpeed(stat, frameCount);
                if (speed == CARD_STAT_SPEED_END) {
                    break;
                }
                record->iconFrameStartTick[frameCount] = record->iconCursor;
                record->iconFrameImageIndex[frameCount] = uniqueIndex;
                record->iconCursor += speed * 4;
                if (CARDGetIconFormat(stat, uniqueIndex) != CARD_STAT_ICON_NONE) {
                    uniqueIndex += 1;
                }
            }

            if (CARDGetIconAnim(stat) == CARD_STAT_ANIM_BOUNCE && frameCount > 2) {
                reverseCount = frameCount - 2;
                destIndex = frameCount;
                srcIndex = frameCount - 2;
                for (i = 0; i < reverseCount; i++) {
                    record->iconFrameStartTick[destIndex] = record->iconCursor;
                    record->iconFrameImageIndex[destIndex] = record->iconFrameImageIndex[srcIndex];
                    record->iconCursor += CARDGetIconSpeed(stat, srcIndex) * 4;
                    destIndex += 1;
                    srcIndex -= 1;
                }
            }
        }

        record->fileNo = fileNo;
        OSLockMutex(&g_cardWorkerState.recordMutex);
        g_cardWorkerState.recordCount += 1;
        OSUnlockMutex(&g_cardWorkerState.recordMutex);
    }

    return result;
}
