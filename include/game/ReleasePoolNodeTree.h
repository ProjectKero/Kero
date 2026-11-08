#ifndef _GAME_RELEASEPOOLNODETREE
#define _GAME_RELEASEPOOLNODETREE

#include "game/ActorPool.h"

struct ActorPool;

void ReleasePoolNodeTree(struct ActorPool *pool, void *node);

#endif
