#ifndef GAME_SQUARETARGET_H
#define GAME_SQUARETARGET_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

void TickSquareTarget(Scene *scene, Actor *actor);
void SetSquareTargetBubble(Actor *actor, Actor *bubble);
Actor *InitSquareTarget(Actor *actor, s32 param);

#endif
