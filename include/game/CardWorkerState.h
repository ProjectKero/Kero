#ifndef GAME_CARDWORKERSTATE_H
#define GAME_CARDWORKERSTATE_H

#include <dolphin/types.h>
#include <dolphin/os/OSMutex.h>

/* Real struct backing the whole previously-unclaimed 0x800AE764-0x800AF1C4
 * .text gap - see game/MaybeStopCardWorkerThread.c, game/CardWorkerThread.c
 * and game/CardWorkerJobs.c. This is a tiny mutex/cond-guarded async job
 * queue: a bunch of small "submit a card job, or if one's already
 * outstanding just return the last cached result" wrapper functions
 * (game/CardWorkerJobs.c, game/MaybeStopCardWorkerThread.c) hand a
 * (channel, opcode, arg1, arg2) tuple to a single background OSThread
 * (g_cardWorkerThread, started by MaybeStartCardWorkerThread) that
 * dispatches on `opcode` via jumptable_8024FD18 and does the actual
 * dolphin/card.h CARD* call (CARDMount/CARDUnmount/CARDFormat/
 * CARDFastDelete/CARDGetStatus+CARDFastOpen+CARDRead/CARDOpen+CARDRead,
 * see game/CardWorkerThread.c's own MaybeCardWorkerThreadMain). Opcode 9
 * is special-cased as "stop the thread" rather than a CARD call - see
 * MaybeStopCardWorkerThread.
 *
 * `result`, `jobSize`, `freeBytes`, `freeBlockCount` and `sectorSize` are
 * the same 5 fields this project's existing game/GetConfigField0x30.c,
 * game/GetConfigField0x44.c and game/GetConfigFields0x38To0x64.c getters
 * already read by raw offset into this struct. Those getters are left
 * unrenamed for now - dozens of existing call sites depend on their
 * current names across the save-screen state-handler cluster - but
 * their doc comments now point back here.
 *
 * `records`/`recordCount` are read (never written) by the DELETE job
 * (game/CardWorkerJobs.c's MaybeSubmitCardDeleteJob's worker-side case) to
 * shift the game's own 0x5B40-stride save-record array down over a
 * deleted slot - the same record stride game/fn_8009E0C4.c/
 * game/fn_8009E96C.c's own save-magic-scan loops already established, and
 * the same stride game/CardFileRecordScan.c's own CardFileRecord struct
 * confirms field-by-field. Both fields are WRITTEN by that file's 2
 * functions (MaybeScanCardFileRecords/MaybeWriteCardFileByName,
 * opcodes 4/8's own callees - see game/CardWorkerThread.c's own
 * comment). */
typedef struct CardWorkerState {
    OSMutex mutex;      /* +0x00: guards every field below except recordMutex's own group */
    OSCond cond;         /* +0x18: signaled by every SubmitCardJob call, waited on by the worker thread */
    s32 channel;          /* +0x20: pending job's CARD channel, or -1 when no job is outstanding */
    s32 opcode;            /* +0x24: pending job's opcode (0-9, see MaybeCardWorkerThreadMain's jumptable) */
    s32 arg1;               /* +0x28: opcode-specific (a fileNo, or a CARDOpen-style fileName pointer, or 0) */
    s32 arg2;                /* +0x2c: opcode-specific (a data buffer pointer, a CARDMount workArea, or 0) */
    s32 result;               /* +0x30: cached result of the last COMPLETED job (a raw CARD_RESULT_* code) */
    s32 freeBytes;             /* +0x34: transient CARDFreeBlocks() byte-count out-param, reused across jobs */
    s32 freeBlockCount;         /* +0x38: transient CARDFreeBlocks() block-count out-param */
    u32 sectorSize;               /* +0x3c: transient CARDGetSectorSize() out-param (MOUNT job only) */
    u32 xferred;                   /* +0x40: cached CARDControl.xferred byte-transfer counter (see
                                     * game/GetCardXferred.c's MaybeGetCardXferred) for progress UI */
    s32 jobSize;                    /* +0x44: written before dispatch - CARD_WORKAREA_SIZE for MOUNT/FORMAT,
                                      * a fixed 0x4000 for DELETE, or the real CARDStat.length/file length for
                                      * a READ job. Exact unifying meaning (a scratch-buffer-size hint vs. a
                                      * progress-bar denominator) not confirmed. */
    OSMutex recordMutex;             /* +0x48: guards `records`/`recordCount` below (separate from `mutex`) */
    void *records;                    /* +0x60: base pointer to the 0x5B40-stride save-record array; writer
                                        * not yet found (see top comment) */
    s32 recordCount;                  /* +0x64: number of valid entries in `records` */
} CardWorkerState;

/* Real globals (.bss). Real storage/definitions live in game/DolphinRuntimeState.c. */
extern CardWorkerState g_cardWorkerState;
extern OSThread g_cardWorkerThread;

#endif
