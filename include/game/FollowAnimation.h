#ifndef GAME_FOLLOWANIMATION_H
#define GAME_FOLLOWANIMATION_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include <dolphin/mtx.h>
#include "game/AnimationNodeState.h"

void UpdateFollowAnimation(Actor *node, AnimationNodeState *state, f32 dt);

/* The two hooks a sub-state type 3 carries: the first starts the state's
 * effect on the chained actors (StopTeleporterFollowerParticles*), the second asks
 * whether it has cleared (AreTeleporterFollowerParticlesDone*). */
typedef s32 (*SubStateHook)(void *ctx);

void StartFollowLimitTimer(Actor *ctx, f32 value, SubStateHook onStart, SubStateHook isClear);

/* Does nothing; `arg` is unused, but its caller passes one. */
void ApplyActorInitValue35(s32 arg);

void SetFollowAnimationWaiting(void *actor);

/* Spawns a positioned emitter actor (type 8, kind 0x1D) at (x, y, z) from `parent`. */
Actor *SpawnFollowAnimation(Actor *parent, f32 x, f32 y, f32 z);

#endif
