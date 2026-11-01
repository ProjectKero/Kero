#ifndef GAME_INVOKEOPTIONALFIELDCALLBACK_H
#define GAME_INVOKEOPTIONALFIELDCALLBACK_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/AnimationNodeState.h"

void UpdateCallbackAnimation(Actor *actor, AnimationNodeState *motion, f32 dt);

#endif
