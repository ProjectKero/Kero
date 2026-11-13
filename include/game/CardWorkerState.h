#ifndef GAME_CARDWORKERSTATE_H
#define GAME_CARDWORKERSTATE_H

#include <dolphin/types.h>
#include <stdint.h>
#include <dolphin/card.h>
#include <dolphin/os/OSMutex.h>
#include <dolphin/os/OSThread.h>

/* One cached memory card file, as built by ScanCardFileRecords and kept
 * current by WriteCardFileByName. g_cardWorkerState.records points at an
 * array of CARD_MAX_FILE of these. */
typedef struct CardFileRecord {
    u8 iconData[0x5A00];         /* +0x0000: banner/icon image data (also the scratch buffer for card reads) */
    u8 comment[0x40];            /* +0x5A00: the file's comment block */
    s32 fileNo;                  /* +0x5A40: CARD directory index */
    CARDStat stat;               /* +0x5A44 */
    s32 iconCursor;              /* +0x5AB0: running icon animation tick total */
    s32 iconFrameStartTick[14];  /* +0x5AB4 */
    s32 iconFrameImageIndex[14]; /* +0x5AEC */
    u8 pad5B24[0x1C];
} CardFileRecord;

/* State of the memory-card worker - see StopCardWorkerThread (game/CardWorker.c),
 * game/CardWorker.c. This is a tiny mutex/cond-guarded async job
 * queue: a bunch of small "submit a card job, or if one's already
 * outstanding just return the last cached result" wrapper functions
 * (game/CardWorker.c) hand a
 * (channel, opcode, arg1, arg2) tuple to a single background OSThread
 * (g_cardWorkerThread, started by StartCardWorkerThread) that
 * dispatches on `opcode` and does the actual
 * dolphin/card.h CARD* call (CARDMount/CARDUnmount/CARDFormat/
 * CARDFastDelete/CARDGetStatus+CARDFastOpen+CARDRead/CARDOpen+CARDRead,
 * see game/CardWorker.c's own CardWorkerThreadMain). Opcode 9
 * is special-cased as "stop the thread" rather than a CARD call - see
 * StopCardWorkerThread.
 *
 * `result`, `jobSize`, `freeBytes`, `freeFileCount` and `sectorSize` each
 * have a getter (GetCardWorkerResult, GetCardJobSize, game/CardWorker.c).
 *
 * `records`/`recordCount` are the directory cache: rebuilt by job 4
 * (ScanCardFileRecords), updated by job 8 (WriteCardFileByName), compacted
 * by job 5 (delete) and cleared by jobs 1-3. */
typedef struct CardWorkerState {
    OSMutex mutex;      /* +0x00: guards every field below except recordMutex's own group */
    OSCond cond;         /* +0x18: signaled by every SubmitCard*Job call, waited on by the worker thread */
    s32 channel;          /* +0x20: pending job's CARD channel, or -1 when no job is outstanding */
    s32 opcode;            /* +0x24: pending job's opcode (0-9, see CardWorkerThreadMain's jumptable) */
    uintptr_t arg1;         /* +0x28: opcode-specific (a fileNo, a CARDStat pointer for the by-name jobs, or 0) */
    uintptr_t arg2;          /* +0x2c: opcode-specific (a data buffer pointer, a CARDMount workArea, or 0) */
    s32 result;               /* +0x30: cached result of the last COMPLETED job (a raw CARD_RESULT_* code) */
    s32 freeBytes;             /* +0x34: transient CARDFreeBlocks() byte-count out-param, reused across jobs */
    s32 freeFileCount;         /* +0x38: transient CARDFreeBlocks() free-file-entry out-param */
    u32 sectorSize;               /* +0x3c: transient CARDGetSectorSize() out-param (MOUNT job only) */
    u32 xferred;                   /* +0x40: cached CARDControl.xferred byte-transfer counter (see
                                     * game/GetCardXferred.c's GetCardXferred) for progress UI */
    s32 jobSize;                    /* +0x44: written before dispatch - CARD_WORKAREA_SIZE for MOUNT/FORMAT,
                                      * a fixed 0x4000 for DELETE, or the CARDStat.length/file length for
                                      * a READ job. Unifying meaning (a scratch-buffer-size hint vs. a
                                      * progress-bar denominator) unknown. */
    OSMutex recordMutex;             /* +0x48: guards `records`/`recordCount` below (separate from `mutex`) */
    CardFileRecord *records;          /* +0x60: scanned directory cache (see ScanCardFileRecords) */
    s32 recordCount;                  /* +0x64: number of valid entries in `records` */
} CardWorkerState;


#endif
