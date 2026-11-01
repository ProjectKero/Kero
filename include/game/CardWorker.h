#ifndef GAME_CARDWORKER_H
#define GAME_CARDWORKER_H

#include <dolphin/types.h>
#include <dolphin/card.h>
#include <dolphin/os.h>
#include "game/SaveSlotSelectState.h"

#include "game/CardWorkerState.h"

s32 StopCardWorkerThread(s32 channel);

s32 GetCardWorkerResult(void);

s32 GetCardJobSize(void);

/* `fileStat` is really the caller's own pre-populated CARDStat (its
 * `fileName` field doubles as CARDOpen's char* argument, its `length`
 * field tells the worker how much to transfer) - see
 * game/CardWorkerThread.c's own opcode-7/8 cases. */
s32 SubmitCardWriteByNameJob(s32 channel, CARDStat *fileStat, struct SaveCardFile *data);
s32 SubmitCardReadByNameJob(s32 channel, CARDStat *fileStat, struct SaveCardFile *buffer);
s32 SubmitCardReadByIdJob(s32 channel, s32 fileNo, void *buffer);
s32 SubmitCardDeleteJob(s32 channel, s32 fileNo);
s32 SubmitCardFormatJob(s32 channel);
/* (Re)scans the whole CARD directory into `data` (a CARD_MAX_FILE-sized
 * buffer) and rebuilds g_cardWorkerState.records from scratch (through
 * ScanCardFileRecords); see game/CardWorkerJobs.c's own doc comment. */
s32 SubmitCardScanRecordsJob(s32 channel, CardFileRecord *data);
s32 SubmitCardUnmountJob(s32 channel);
s32 SubmitCardMountJob(s32 channel, void *workArea);

s32 StartCardWorkerThread(u8 *stackBase, u32 stackSize, OSPriority priority);
void *CardWorkerThreadMain(void *arg);

extern OSThread g_cardWorkerThread;
/* Real globals (.bss). Real storage/definitions live in game/DolphinRuntimeState.c. */
extern CardWorkerState g_cardWorkerState;

s32 GetCardFreeFileCount(void);
s32 GetCardFreeBlockCount(void);
s32 GetCardRecordCount(void);


s32 ScanCardFileRecords(int channel, CardFileRecord *records);

s32 WriteCardFileByName(int channel, CARDStat *fileStat, void *data);

#endif
