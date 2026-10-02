#ifndef GAME_TICKACTORCODE07_H
#define GAME_TICKACTORCODE07_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode7ExtraData.h"
#include "game/ActorTick.h"

s32 TickActorCode07(ActorTick *tick, Actor *actor);
void TickActorCode07State1(ActorTick *tick, Actor *actor, ActorCode7Body *body);

#endif
