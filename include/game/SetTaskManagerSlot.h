#ifndef _GAME_SETTASKMANAGERSLOT
#define _GAME_SETTASKMANAGERSLOT

#include <dolphin/types.h>

void SetTaskManagerSlot(s32 slot, void *task);
s32 GetTaskManagerSlotId(s32 slot);
BOOL FreeTaskFromPool(void *task);

#endif
