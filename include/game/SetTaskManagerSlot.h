#ifndef _GAME_SETTASKMANAGERSLOT
#define _GAME_SETTASKMANAGERSLOT

#include <dolphin/types.h>

void MaybeSetTaskManagerSlot(s32 slot, void *task);
s32 MaybeGetTaskManagerSlotId(s32 slot);
BOOL MaybeFreeTaskFromPool(void *task);

#endif
