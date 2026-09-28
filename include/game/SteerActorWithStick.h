#ifndef GAME_STEERACTORWITHSTICK_H
#define GAME_STEERACTORWITHSTICK_H

#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/Scene.h"

void SteerActorWithStick(CollisionNode *node, s32 stickX, s32 stickY, SceneView *view);

#endif
