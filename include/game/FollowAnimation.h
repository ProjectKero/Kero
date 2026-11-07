#ifndef GAME_FOLLOWANIMATION_H
#define GAME_FOLLOWANIMATION_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include <dolphin/mtx.h>
#include "game/AnimationNodeState.h"

void UpdateFollowAnimation(Actor *node, AnimationNodeState *state, f32 dt);

void StartFollowLimitTimer(Actor *ctx, f32 value, FollowHook onLimit, FollowHook canFinish);

/* Does nothing; `arg` is unused, but its caller passes one. */
void ApplyActorInitValue35(s32 arg);

void SetFollowAnimationWaiting(void *actor);

/* Spawns a positioned emitter actor (type 8, kind 0x1D) at (x, y, z) from `parent`. */
Actor *SpawnFollowAnimation(Actor *parent, f32 x, f32 y, f32 z);

#endif
