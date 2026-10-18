#ifndef GAME_SPARKPARTICLES_H
#define GAME_SPARKPARTICLES_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/SparkPool.h"
#include "game/Scene.h"

struct TaskParticle;

struct ParticleTask;

struct SparkPool;

/* Real canonical signature is 0-arg - confirmed via its own ground-
 * truth disasm (StartSparkleBurst's own doc comment): the very first
 * instruction unconditionally overwrites r3 with its own sda21 global
 * load before ever reading it, so any incoming argument register is
 * discarded. 3 of its 6 real callers already agreed; the other 3
 * passed g_levelData as a genuinely dead extra argument. */
void StopSparkleBurst(void);

s32 StartSparkleBurst(void *pos, s32 follow, f32 duration);
s32 FadeSparkleBurstTail(void *self, struct TaskParticle *f);
s32 TickSparkleBurst(struct ParticleTask *task, f32 dt);
s32 StartSparkleGlow(void *actor, f32 duration);
void StopSparkleGlow(void);
s32 IsSparkleGlowActive(void);
s32 StartSparkleGlowAt(void *pos, void *actor, f32 duration);
s32 PullSparkleGlowParticles(void *unused, void *particle, f32 t);
s32 TickSparkleGlow(struct ParticleTask *task, f32 dt);
s32 StartSparkleFlash(Actor *actor);
void DrawFadingParticleItem(SceneView *view, Actor *node, void *item);
void DrawRingStrip(s32 rowIndex, s32 color, f32 outer, f32 inner, f32 height, f32 fade);
s32 TickSparkleFlash(struct ParticleTask *task, f32 dt);
void DrawParticleGlintQuads(struct SceneView *view, Actor *node, void *item);
BOOL SpawnSpark(f32 *v);

/* Steps every live particle of the SparkPool `task` by `dt` seconds (the task
 * function of the sparkle node's light pool): ages it, grows it, advances its
 * color (AddScaledVec4) and grows the pool's bounds to hold it. Returns 0. */
s32 StepSparkPoolParticles(struct SparkPool *pool, f32 dt);

Actor *SpawnSparkleNode(void);

#endif
