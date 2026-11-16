#ifndef GAME_PARTICLETASKS_H
#define GAME_PARTICLETASKS_H

#include <dolphin/types.h>
#include "game/ParticleTaskManager.h"
#include <dolphin/mtx.h>
#include "game/ParticleEmitter.h"
#include "game/TextureCacheEntry.h"
#include "game/ParticleHeader.h"

/* A task's per-frame callback. Tasks come in several layouts, so it takes
 * the task as void * and each tick names it by its own type. */
typedef s32 (*ParticleTaskTickFn)(void *task, f32 dt);

void *AllocParticleTask(s32 count, void *initVec, ParticleTaskTickFn tick, ParticleHookFn hook, u32 stride);

void ResetParticleTaskManager(void);

ParticleTaskManager *AllocParticleTaskManager(s32 count);

/* The tick of a ParticleEmitter (see AllocParticleTask): steps every live particle by
 * `dt` seconds and grows the task's bounds to hold them. Returns how many
 * were stepped. */
s32 StepParticleTask(struct ParticleEmitter *task, f32 dt);

void ResolveParticleTaskManagerTexture(ParticleEmitter *ctx, s32 slot);

f32 RandomSpreadClamped(f32 value, f32 rate, f32 min, f32 max);

/* Runs a ParticleEmitter as an emitter: steps its particles and starts the new
 * ones it owes this frame. Returns 0 if the task's own tick ended it, 1
 * otherwise. */
s32 UpdateParticleEmitter(struct ParticleEmitter *task, f32 dt);

/* Gravity for TaskParticle.gravityScale; [1] is zero and unread. */
extern Vec g_particleGravity[2];

struct ParticleEmitter;

void SetParticleTaskManagerSlot(s32 slot, TextureCacheEntry *texture);
s32 GetParticleTaskManagerSlotId(s32 slot);
BOOL FreeTaskFromPool(struct ParticleEmitter *task);

#endif
