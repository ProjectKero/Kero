#ifndef GAME_PERSISTENTGAMESTATE_H
#define GAME_PERSISTENTGAMESTATE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/PsVec.h"
#include "game/AlignedQuaternion.h"

/* The root position CacheAnimChannelOrigin last returned. */
extern Vec g_animChannelOrigin;

/* The posed bone matrices of the skeleton being drawn (PoseActorSkeleton). */
extern Mtx44 g_boneMatrices[64];

#endif
