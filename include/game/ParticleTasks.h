#ifndef GAME_PARTICLETASKS_H
#define GAME_PARTICLETASKS_H

#include <dolphin/types.h>
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/TaskManager.h"
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* A task's per-frame callback. Each one takes its own task type, so it is
 * cast to this type where the task is allocated. */
typedef s32 (*TaskTickFn)(void *task, f32 dt);

void *AllocTask(s32 count, void *initVec, TaskTickFn tick, s32 userData, u32 stride);

void ResetTaskManager(void);

TaskManager *AllocTaskManager(s32 count);

/* The tick of a ParticleTask (see AllocTask): steps every live particle by
 * `dt` seconds and grows the task's bounds to hold them. Returns how many
 * were stepped. */
s32 StepParticleTask(struct ParticleTask *task, f32 dt);

void ResolveTaskManagerTexture(void *ctx, s32 slot);

f32 RandomSpreadClamped(f32 value, f32 rate, f32 min, f32 max);

/* Runs a ParticleTask as an emitter: steps its particles and starts the new
 * ones it owes this frame. Returns 0 if the task's own tick ended it, 1
 * otherwise. */
s32 UpdateParticleEmitter(struct ParticleTask *task, f32 dt);

/* Gravity for TaskParticle.gravityScale; [1] is zero and unread. */
extern Vec g_particleGravity[2];

#endif
