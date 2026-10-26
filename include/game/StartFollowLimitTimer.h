#ifndef GAME_STARTFOLLOWLIMITTIMER_H
#define GAME_STARTFOLLOWLIMITTIMER_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* The two hooks a sub-state type 3 carries: the first starts the state's
 * effect on the chained actors (StopTeleporterFollowerParticles*), the second asks
 * whether it has cleared (AreTeleporterFollowerParticlesDone*). */
typedef s32 (*SubStateHook)(void *ctx);

void StartFollowLimitTimer(Actor *ctx, f32 value, SubStateHook onStart, SubStateHook isClear);

/* Does nothing; `arg` is unused, but its caller passes one. */
void ApplyActorInitValue35(s32 arg);

void SetFollowAnimationWaiting(void *actor);

#endif
