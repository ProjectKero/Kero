#ifndef GAME_POOLNODELIST_H
#define GAME_POOLNODELIST_H

#include "game/Actor.h"
#include <dolphin/types.h>

extern Actor **g_actorPool;

void UnpoolActor(Actor *node);
void PoolActor(Actor *owner, Actor *node);

struct ShapeTable;

struct ShapeRecord *LinkPoolNodeToChain(struct ShapeTable *base, s32 idx1, s32 idx2);

void SetActorPool(Actor **pool);

#endif
