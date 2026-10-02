#ifndef GAME_TICKACTORCODE2A_H
#define GAME_TICKACTORCODE2A_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode2AExtraData.h"
#include "game/ActorTick.h"

void TickActorCode2A(ActorTick *tick, Actor *actor);
s32 TickActorCode2AIdle(ActorTick *tick, Actor *actor, ActorCode2AExtraData *extra);

#endif
