#ifndef GAME_TICKTINYTEE_H
#define GAME_TICKTINYTEE_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/TinyTeeExtraData.h"
#include "game/Scene.h"

s32 TickTinyTee(Scene *scene, Actor *actor);
void TickTinyTeeHolding(Scene *scene, Actor *actor, ActorCode7Body *body);

#endif
