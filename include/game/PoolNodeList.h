#ifndef GAME_POOLNODELIST_H
#define GAME_POOLNODELIST_H

#include "game/Actor.h"

extern Actor **g_actorPool;

void UnpoolActor(Actor *node);
void PoolActor(Actor *owner, Actor *node);

#endif
