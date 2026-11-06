#ifndef GAME_FINDCHILDACTORBYTYPE_H
#define GAME_FINDCHILDACTORBYTYPE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ApproachValue.h"
#include "game/ActorPool.h"
#include <dolphin/mtx.h>

struct Actor;

struct Actor *FindChildActorByType(struct Actor *owner, s32 kind);

/* Returns 1 while the value is still on its way, 0 once it has reached the target. */
s32 TickApproachIntegratorWidget(ApproachValue *approach);

struct ActorPool;

void ReleasePoolNodeTree(struct ActorPool *pool, void *node);

void Mtx44ToMtx33(Mtx44 src, Mtx33 dst);

/* A second copy of Mtx33ToMtx44: expands a Mtx33 into a Mtx44. The game
 * has two independent copies of this function. */
void Mtx33ToMtx44Alt(Mtx44 dst, Mtx33 src);

#endif
