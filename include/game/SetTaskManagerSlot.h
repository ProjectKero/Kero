#ifndef _GAME_SETTASKMANAGERSLOT
#define _GAME_SETTASKMANAGERSLOT

#include <dolphin/types.h>
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"

struct ParticleTask;

void SetTaskManagerSlot(s32 slot, TextureCacheEntry *texture);
s32 GetTaskManagerSlotId(s32 slot);
BOOL FreeTaskFromPool(struct ParticleTask *task);

#endif
