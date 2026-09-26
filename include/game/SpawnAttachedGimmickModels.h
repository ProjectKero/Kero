#ifndef _GAME_SPAWNATTACHEDGIMMICKMODELS
#define _GAME_SPAWNATTACHEDGIMMICKMODELS

#include <dolphin/types.h>
#include "game/Actor.h"

typedef struct GimmickPartOwner {
    u32 unk00;
    Actor *actor;     /* +0x04 */
    Actor *parts[2];  /* +0x08 */
} GimmickPartOwner;

Actor *SpawnAttachedGimmickModels(GimmickPartOwner *owner, s32 kind);

#endif
