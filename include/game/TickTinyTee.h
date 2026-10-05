#ifndef GAME_TICKACTORCODE07_H
#define GAME_TICKACTORCODE07_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/TinyTeeExtraData.h"
#include "game/Scene.h"

s32 TickTinyTee(Scene *scene, Actor *actor);
void TickTinyTeeHolding(Scene *scene, Actor *actor, ActorCode7Body *body);

#endif
