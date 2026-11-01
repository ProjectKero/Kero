#ifndef GAME_SPINANIMATION_H
#define GAME_SPINANIMATION_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include <dolphin/mtx.h>
#include "game/AnimationNodeState.h"

void UpdateMatrixSpinAnimation(Actor *node, AnimationNodeState *state, f32 dt);
Actor *AttachMatrixSpinAnimation(Actor *owner, s32 kind);

#endif
