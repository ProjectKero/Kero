#ifndef _GAME_RELEASEPOOLNODETREE
#define _GAME_RELEASEPOOLNODETREE

#include <dolphin/types.h>
#include "game/ActorPool.h"

struct ActorPool;

void ReleasePoolNodeTree(struct ActorPool *pool, void *node);

#endif
