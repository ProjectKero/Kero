#ifndef GAME_STARTFOLLOWLIMITTIMER_H
#define GAME_STARTFOLLOWLIMITTIMER_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* The two hooks a sub-state type 3 carries: the first starts the state's
 * effect on the chained actors (StopTeleporterFollowerParticles*), the second asks
 * whether it has cleared (AreTeleporterFollowerParticlesDone*). */
typedef s32 (*SubStateHook)(void *ctx);

void StartFollowLimitTimer(Actor *ctx, f32 value, SubStateHook onStart, SubStateHook isClear);

/* ApplyActorInitValue35(s32 arg): a real no-op that genuinely takes an argument it
 * never reads - NOT a caller/callee arg-count mismatch (a prior pass
 * wrongly inferred a 0-arg signature from the empty body alone, which is
 * unfalsifiable: an empty body compiles identically regardless of
 * declared parameter count). The sole caller's own disasm-confirmed
 * behavior of setting up a real argument is the actual evidence, and it
 * points the other way - same "dead-but-real parameter" pattern as
 * ReleaseActor/ProjectActorDecal elsewhere. */
void ApplyActorInitValue35(s32 arg);

void SetFollowAnimationWaiting(void *actor);

#endif
