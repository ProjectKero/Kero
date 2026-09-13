#ifndef GAME_CARDWORKERJOBS_H
#define GAME_CARDWORKERJOBS_H

#include <dolphin/types.h>
#include <dolphin/card.h>

/* `fileStat` is really the caller's own pre-populated CARDStat (its
 * `fileName` field doubles as CARDOpen's char* argument, its `length`
 * field tells the worker how much to transfer) - see
 * game/CardWorkerThread.c's own opcode-7/8 cases. */
s32 SubmitCardWriteByNameJob(s32 channel, CARDStat *fileStat, void *data);
s32 SubmitCardReadByNameJob(s32 channel, CARDStat *fileStat, void *buffer);
s32 SubmitCardReadByIdJob(s32 channel, s32 fileNo, void *buffer);
s32 SubmitCardDeleteJob(s32 channel, s32 fileNo);
s32 SubmitCardFormatJob(s32 channel);
/* (Re)scans the whole CARD directory into `data` (a CARD_MAX_FILE-sized
 * buffer) and rebuilds g_cardWorkerState.records from scratch - was
 * MaybeSubmitCardWriteJob, a name coined before its real callee
 * (MaybeScanCardFileRecords) was recovered; see game/CardWorkerJobs.c's
 * own doc comment. */
s32 SubmitCardScanRecordsJob(s32 channel, void *data);
s32 SubmitCardUnmountJob(s32 channel);
s32 SubmitCardMountJob(s32 channel, CARDMemoryCard *workArea);

#endif
