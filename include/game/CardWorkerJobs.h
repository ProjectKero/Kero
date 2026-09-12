#ifndef GAME_CARDWORKERJOBS_H
#define GAME_CARDWORKERJOBS_H

#include <dolphin/types.h>
#include <dolphin/card.h>

/* `fileStat` is really the caller's own pre-populated CARDStat (its
 * `fileName` field doubles as CARDOpen's char* argument, its `length`
 * field tells the worker how much to transfer) - see
 * game/CardWorkerThread.c's own opcode-7/8 cases. */
s32 MaybeSubmitCardWriteByNameJob(s32 channel, CARDStat *fileStat, void *data);
s32 MaybeSubmitCardReadByNameJob(s32 channel, CARDStat *fileStat, void *buffer);
s32 MaybeSubmitCardReadByIdJob(s32 channel, s32 fileNo, void *buffer);
s32 MaybeSubmitCardDeleteJob(s32 channel, s32 fileNo);
s32 MaybeSubmitCardFormatJob(s32 channel);
s32 MaybeSubmitCardWriteJob(s32 channel, void *data);
s32 MaybeSubmitCardUnmountJob(s32 channel);
s32 MaybeSubmitCardMountJob(s32 channel, CARDMemoryCard *workArea);

#endif
