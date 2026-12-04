#ifndef GAME_PARTICLEEFFECTPRESETS_H
#define GAME_PARTICLEEFFECTPRESETS_H

#include <dolphin/types.h>
#include "game/ParticleEmitter.h"
#include "game/Actor.h"
#include "game/GameState.h"
#include "game/Scene.h"

/* Particle effect presets. Each effect task is made of a task init (sets the
 * task's flags, lifetime and size ranges), a tick (TickPresetEmitter inlined
 * with the effect's preset) and the preset itself, which fills in every
 * particle (TaskParticle) the tick starts. */

s32 TickUnusedDirtClodDustPreset(void *task, f32 dt);
s32 TickDirtClodDustPreset(void *task, f32 dt);
s32 TickPlayerChasePreset(void *task, f32 dt);
s32 TickInwardScatterPreset(void *task, f32 dt);
s32 TickOutwardScatterPreset(void *task, f32 dt);
s32 TickInwardHalfScatterPreset(void *task, f32 dt);
s32 TickSmushyFlashPreset(void *task, f32 dt);
s32 TickSmushySmokePreset(void *task, f32 dt);
void InitUnusedDirtClodDustPreset(Actor **bounds, TaskParticle *record);
void InitDirtClodDustPreset(Actor **bounds, TaskParticle *record);
void InitPlayerChasePreset(Actor **bounds, TaskParticle *record);
void InitInwardScatterPreset(Actor **bounds, TaskParticle *record);
void InitOutwardScatterPreset(Actor **bounds, TaskParticle *record);
void InitInwardHalfScatterPreset(Actor **bounds, TaskParticle *record);
void InitSmushyFlashPreset(Actor **bounds, TaskParticle *record);
void InitSmushySmokePreset(Actor **bounds, TaskParticle *record);
void ConfigureUnusedTexturedDirtClodDustEffect(void *task);
void ConfigureUnusedDirtClodDustEffect(void *task);
void ConfigureTexturedDirtClodDustEffect(void *task);
void ConfigureDirtClodDustEffect(void *task);
void ConfigurePlayerChaseEffect(void *task);
void ConfigureInwardScatterEffect(void *task);
void ConfigureOutwardScatterEffect(void *task);
void ConfigureInwardHalfScatterEffect(void *task);
void ConfigureSmushyFlashEffect(void *task);
void ConfigureSmushySmokeEffect(void *task);

struct LevelData;
struct Scene;

void ReleaseLevelEffectActors(struct LevelData *level, struct Scene *scene);
void DrawLevelEffectActors(struct LevelData *level, struct Scene *scene);
void TickLevelEffectActorTrails(struct LevelData *level, struct Scene *scene);

/* The level's effect actor number `idx`, made on first use. */
Actor *GetLevelEffectActor(s32 idx);

#endif
