#ifndef GAME_PARTICLETASKMANAGER_H
#define GAME_PARTICLETASKMANAGER_H

#include <dolphin/types.h>
#include "game/TextureCacheEntry.h"
#include "game/TexBindingCache.h"

/* The particle task manager: 8 fixed texture slots (SetParticleTaskManagerSlot)
 * and a pool of AllocParticleTask bodies. */
typedef struct ParticleTaskManager {
    u8 pad00[0x20];
    TextureCacheEntry *textures[8]; /* 0x20 */
    s32 taskCount;                  /* 0x40 */
    void *tasks[];                  /* 0x44: taskCount entries, NULL when free */
} ParticleTaskManager;

extern ParticleTaskManager *g_particleTaskManager;

#endif
