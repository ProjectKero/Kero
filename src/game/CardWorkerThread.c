#include <dolphin/types.h>
#include <dolphin/os/OSMutex.h>
#include <dolphin/os/OSCache.h>
#include <dolphin/card.h>
#include <string.h>
#include "game/CardWorkerState.h"
#include "game/CardWorkerThread.h"

/* Real callees (game/CardFileRecordScan.c) that opcodes 4/8 below
 * delegate to entirely - outside this cluster's own former
 * 0x800AE764-0x800AF1C4 gap, but part of the same cluster (see
 * include/game/CardWorkerState.h). See game/CardWorkerJobs.c's own top
 * comment for their submit-side wrappers. */
extern s32 MaybeScanCardFileRecords(s32 channel, void *data);
extern s32 MaybeWriteCardFileByName(s32 channel, CARDStat *fileStat, void *data);

/**
 * @note Address: 0x800AE804
 * @note Size: 0xA0
 * @note Match: 100%
 *
 * Initializes g_cardWorkerState's 2 mutexes and its cond, then creates
 * and resumes the background card-job worker thread (g_cardWorkerThread,
 * running MaybeCardWorkerThreadMain below). Real callers:
 * game/MaybeInitSaveScreenState.c and game/SaveSlotSelectState.c both
 * call `MaybeStartCardWorkerThread(state+0x2DF9E0, 0x1000, 0x12)` right
 * after the save-screen state's own post-memset block init.
 */
s32 MaybeStartCardWorkerThread(u8 *stackBase, u32 stackSize, OSPriority priority) {
    OSInitMutex(&g_cardWorkerState.mutex);
    OSInitMutex(&g_cardWorkerState.recordMutex);
    OSInitCond(&g_cardWorkerState.cond);
    OSCreateThread(&g_cardWorkerThread, MaybeCardWorkerThreadMain, NULL, stackBase, stackSize, priority, 1);
    return OSResumeThread(&g_cardWorkerThread);
}

/**
 * @note Address: 0x800AE8A4
 * @note Size: 0x3D0
 * @note Match: 82%
 *
 * The card-job worker thread's own entry point (started by
 * MaybeStartCardWorkerThread above, running until opcode 9 -
 * MaybeStopCardWorkerThread.c - sets its exit flag). Loops forever:
 * waits on g_cardWorkerState.cond until a job is submitted (`channel`
 * != -1, by any game/CardWorkerJobs.c wrapper or
 * MaybeStopCardWorkerThread), snapshots the job's own
 * channel/opcode/arg1/arg2 fields, unlocks, then dispatches on `opcode`
 * via the real retail jumptable_8024FD18 (10 entries, opcodes 0-9) to do
 * the actual dolphin/card.h CARD call. Once the dispatched case
 * completes, re-locks, caches its result into `g_cardWorkerState.result`
 * and resets `g_cardWorkerState.channel` back to -1 (idle) before
 * looping back to wait for the next job.
 *
 * Opcode 0 is a genuine no-op (falls straight through to the
 * result-store/reset tail without assigning a fresh result - retail
 * reuses whatever the PREVIOUS iteration's result register happened to
 * hold; reproduced here as `result` never being reset at the top of the
 * loop either, matching that same stale-value-on-opcode-0 behavior).
 * Opcodes 4 and 8 delegate entirely to 2 near-identically-sized
 * (0x51C/0x518) worker functions (MaybeScanCardFileRecords/
 * MaybeWriteCardFileByName, game/CardFileRecordScan.c) outside this
 * cluster's own address range - a directory-scan/rebuild job and a
 * write-via-temp-file-then-rename job, respectively (opcode 4's own
 * MaybeSubmitCardScanRecordsJob wrapper - was MaybeSubmitCardWriteJob -
 * and MaybeSubmitCardWriteByNameJob are the only 2 submit-side wrappers
 * that don't pre-cache MaybeGetCardXferred(), consistent with neither
 * being a simple single-shot CARD read/write). `records`/`recordCount`
 * (the 0x5B40-stride save-record array touched by opcode 5's DELETE
 * case) are written by both of those 2 functions - see
 * include/game/CardWorkerState.h's own top comment and
 * game/CardFileRecordScan.c's own CardFileRecord writeup.
 *
 * Real logic and every CARD call/argument independently
 * cross-checked against this file's own real callers (dozens of
 * game/fn_8009*.c and game/sweep/*.c save-screen sub-state handlers,
 * see game/CardWorkerJobs.c for the per-opcode wrapper argument shapes
 * those confirm) and against dolphin/card.h's real prototypes. Every
 * one of the 10 opcode cases lines up address-for-address with retail's
 * own per-case boundaries (cross-checked case by case against direct
 * disasm of the retail object) except cases 5/6/7, each 1-3 instructions
 * short: retail keeps an early-failure branch as 2 instructions
 * (`bf <cond>,+8; b <tail>`) where this compiles to 1 (`b<cond> <tail>`
 * directly) - a genuine branch-shape tie on the early-exit checks inside
 * CARDFastDelete's post-check (case 5) and the CARDGetStatus/CARDFastOpen
 * chains (case 6) and CARDOpen chain (case 7), not a logic gap. 936/976
 * bytes present; not chased instruction-by-instruction the way the small
 * submit wrappers in game/CardWorkerJobs.c were, given this function's
 * size (~244 instructions).
 */
void *MaybeCardWorkerThreadMain(void *arg) {
    BOOL exit;
    s32 result;
    s32 channel, opcode, arg1, arg2;
    u8 *record;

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

            case 1: { /* MOUNT */
                s32 mountResult;

                OSLockMutex(&g_cardWorkerState.recordMutex);
                g_cardWorkerState.recordCount = 0;
                OSUnlockMutex(&g_cardWorkerState.recordMutex);
                g_cardWorkerState.jobSize = CARD_WORKAREA_SIZE;
                mountResult = CARDMount(channel, (CARDMemoryCard *) arg2, NULL);
                if (mountResult == CARD_RESULT_BROKEN) {
                    result = CARDGetSectorSize(channel, &g_cardWorkerState.sectorSize);
                    if (result < 0) {
                        break;
                    }
                    mountResult = CARDCheck(channel);
                } else if (mountResult >= CARD_RESULT_BROKEN) {
                    if (mountResult == 0) {
                        result = CARDGetSectorSize(channel, &g_cardWorkerState.sectorSize);
                        if (result < 0) {
                            break;
                        }
                        mountResult = CARDCheck(channel);
                    }
                } else if (mountResult == CARD_RESULT_ENCODING) {
                    result = CARDGetSectorSize(channel, &g_cardWorkerState.sectorSize);
                    if (result < 0) {
                        break;
                    }
                }
                if (mountResult == 0) {
                    mountResult = CARDFreeBlocks(channel, &g_cardWorkerState.freeBytes, &g_cardWorkerState.freeBlockCount);
                }
                result = mountResult;
                break;
            }

            case 2: /* UNMOUNT */
                OSLockMutex(&g_cardWorkerState.recordMutex);
                g_cardWorkerState.recordCount = 0;
                OSUnlockMutex(&g_cardWorkerState.recordMutex);
                result = CARDUnmount(channel);
                break;

            case 3: /* FORMAT */
                g_cardWorkerState.jobSize = CARD_WORKAREA_SIZE;
                result = CARDFormat(channel);
                if (result == 0) {
                    result = CARDFreeBlocks(channel, &g_cardWorkerState.freeBytes, &g_cardWorkerState.freeBlockCount);
                }
                break;

            case 4: /* delegates to MaybeScanCardFileRecords - see this file's own top comment */
                result = MaybeScanCardFileRecords(channel, (void *) arg2);
                break;

            case 5: /* DELETE */
                g_cardWorkerState.jobSize = 0x4000;
                {
                    s32 status = CARDFastDelete(channel, arg1);
                    if (status >= 0) {
                        record = (u8 *) g_cardWorkerState.records;
                        if (record != NULL) {
                            while (record < (u8 *) g_cardWorkerState.records + g_cardWorkerState.recordCount * 0x5B40) {
                                if (*(s32 *) (record + 0x5A40) == channel) {
                                    OSLockMutex(&g_cardWorkerState.recordMutex);
                                    memmove(record, record + 0x5B40,
                                            (u8 *) g_cardWorkerState.records + g_cardWorkerState.recordCount * 0x5B40 - (record + 0x5B40));
                                    g_cardWorkerState.recordCount -= 1;
                                    DCStoreRange(record, (u8 *) g_cardWorkerState.records + g_cardWorkerState.recordCount * 0x5B40 - record);
                                    OSUnlockMutex(&g_cardWorkerState.recordMutex);
                                }
                                record += 0x5B40;
                            }
                        }
                        status = CARDFreeBlocks(channel, &g_cardWorkerState.freeBytes, &g_cardWorkerState.freeBlockCount);
                    }
                    result = status;
                }
                break;

            case 6: { /* READ by index */
                CARDStat stat;
                CARDFileInfo fileInfo;
                s32 status;

                status = CARDGetStatus(channel, arg1, &stat);
                if (status >= 0) {
                    status = CARDFastOpen(channel, arg1, &fileInfo);
                    if (status >= 0) {
                        g_cardWorkerState.jobSize = stat.length;
                        status = CARDRead(&fileInfo, (void *) arg2, stat.length, 0);
                        CARDClose(&fileInfo);
                    }
                }
                result = status;
                break;
            }

            case 7: { /* READ by name - arg1 is the caller's own CARDStat (see include/game/CardWorkerJobs.h) */
                CARDFileInfo fileInfo;
                CARDStat *fileStat = (CARDStat *) arg1;
                s32 status;

                status = CARDOpen(channel, fileStat->fileName, &fileInfo);
                if (status >= 0) {
                    g_cardWorkerState.jobSize = fileStat->length;
                    status = CARDRead(&fileInfo, (void *) arg2, fileStat->length, 0);
                    CARDClose(&fileInfo);
                }
                result = status;
                break;
            }

            case 8: /* delegates to MaybeWriteCardFileByName - see this file's own top comment */
                result = MaybeWriteCardFileByName(channel, (CARDStat *) arg1, (void *) arg2);
                break;

            case 9: /* stop - see game/MaybeStopCardWorkerThread.c */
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
