#ifndef _GAME_SETTASKMANAGERSLOT
#define _GAME_SETTASKMANAGERSLOT

#include <dolphin/types.h>
#include "game/TextureCacheEntry.h"
#include "game/Actor.h"
#include "game/ParticleTask.h"

struct ParticleTask;

void SetParticleTaskManagerSlot(s32 slot, TextureCacheEntry *texture);
s32 GetParticleTaskManagerSlotId(s32 slot);
BOOL FreeTaskFromPool(struct ParticleTask *task);

#endif
