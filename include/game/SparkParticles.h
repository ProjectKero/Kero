#ifndef GAME_SPARKPARTICLES_H
#define GAME_SPARKPARTICLES_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/SparkPool.h"
#include "game/Scene.h"
#include "game/ParticleEmitter.h"

struct TaskParticle;

struct ParticleEmitter;

struct SparkPool;

void StopSmokePuffs(void);

s32 StartSmokePuffs(void *pos, s32 follow, f32 duration);
s32 FadeSmokePuffTail(void *self, struct TaskParticle *f);
s32 TickSmokePuffs(struct ParticleEmitter *task, f32 dt);
s32 StartDustCloud(Actor *actor, f32 duration);
void StopDustCloud(void);
s32 IsDustCloudActive(void);
s32 StartDustCloudAt(void *pos, void *actor, f32 duration);
s32 PullDustCloudParticles(void *unused, void *particle, f32 t);
s32 TickDustCloud(struct ParticleEmitter *task, f32 dt);
s32 StartSparkleFlash(Actor *actor);
void DrawFadingParticleItem(SceneView *view, Actor *node, void *item);
void DrawRingStrip(s32 rowIndex, s32 color, f32 outer, f32 inner, f32 height, f32 fade);
s32 TickSparkleFlash(struct ParticleEmitter *task, f32 dt);
void DrawParticleGlintQuads(struct SceneView *view, Actor *node, void *item);
BOOL SpawnSpark(f32 *v);

/* Steps every live particle of the SparkPool `task` by `dt` seconds (the task
 * function of the sparkle node's light pool): ages it, grows it, advances its
 * color (AddScaledVec4) and grows the pool's bounds to hold it. Returns 0. */
s32 StepSparkPoolParticles(struct SparkPool *pool, f32 dt);

Actor *SpawnSparkleNode(void);

#endif
