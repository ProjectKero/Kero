#ifndef GAME_FROGEFFECTS_H
#define GAME_FROGEFFECTS_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/RipplePool.h"
#include "game/Scene.h"
#include "game/ParticleEmitter.h"

struct TaskParticle;

struct ParticleEmitter;

struct RipplePool;

void StopSmokePuffs(void);

s32 StartSmokePuffs(void *pos, s32 follow, f32 duration);
s32 FadeSmokePuffTail(struct ParticleEmitter *task, struct TaskParticle *f, f32 dt);
s32 TickSmokePuffs(struct ParticleEmitter *task, f32 dt);
s32 StartDustCloud(Actor *actor, f32 duration);
void StopDustCloud(void);
s32 IsDustCloudActive(void);
s32 StartDustCloudAt(void *pos, void *actor, f32 duration);
s32 PullDustCloudParticles(struct ParticleEmitter *unused, struct TaskParticle *particle, f32 t);
s32 TickDustCloud(struct ParticleEmitter *task, f32 dt);
s32 StartSplash(Actor *actor);
void DrawFadingParticleItem(SceneView *view, Actor *node, void *item);
void DrawRingStrip(s32 rowIndex, s32 color, f32 outer, f32 inner, f32 height, f32 fade);
s32 TickSplash(struct ParticleEmitter *task, f32 dt);
void DrawRippleQuads(struct SceneView *view, Actor *node, void *item);
BOOL SpawnRipple(f32 *v);

/* Steps every live particle of the RipplePool `task` by `dt` seconds (the task
 * function of the effects node's ripple pool): ages it, grows it, advances its
 * color (AddScaledVec4) and grows the pool's bounds to hold it. Returns 0. */
s32 StepRipplePool(struct RipplePool *pool, f32 dt);

Actor *SpawnFrogEffectsNode(void);

#endif
