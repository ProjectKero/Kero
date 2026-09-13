#ifndef GAME_CARDFILERECORDSCAN
#define GAME_CARDFILERECORDSCAN

#include <dolphin/types.h>
#include <dolphin/card.h>

s32 MaybeScanCardFileRecords(s32 channel, void *data);

s32 MaybeWriteCardFileByName(s32 channel, CARDStat *fileStat, void *data);

#endif
