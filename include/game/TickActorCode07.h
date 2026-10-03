#ifndef GAME_TICKACTORCODE07_H
#define GAME_TICKACTORCODE07_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode7ExtraData.h"
#include "game/Scene.h"

s32 TickActorCode07(Scene *scene, Actor *actor);
void TickActorCode07State1(Scene *scene, Actor *actor, ActorCode7Body *body);

#endif
