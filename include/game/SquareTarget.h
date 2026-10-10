#ifndef GAME_SQUARETARGET_H
#define GAME_SQUARETARGET_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

/* How far above or below the target a player still counts as on its level. */
extern f32 g_squareTargetHeightRange;

void TickSquareTarget(Scene *scene, Actor *actor);
void SetSquareTargetBubble(Actor *actor, Actor *bubble);
Actor *InitSquareTarget(Actor *actor, s32 param);

#endif
