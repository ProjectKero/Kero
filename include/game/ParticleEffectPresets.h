#ifndef GAME_PARTICLEEFFECTPRESETS_H
#define GAME_PARTICLEEFFECTPRESETS_H

#include <dolphin/types.h>
#include "game/ParticleTask.h"

/* Particle effect presets. Each effect task is made of a task init (sets the
 * task's flags, lifetime and size ranges), a tick (TickPresetEmitter inlined
 * with the effect's preset) and the preset itself, which fills in every
 * particle (TaskParticle) the tick starts. */

s32 TickScatterPreset(void *task, f32 dt);
s32 TickScatterPresetCopy(void *task, f32 dt);
s32 TickPlayerChasePreset(void *task, f32 dt);
s32 TickInwardScatterPreset(void *task, f32 dt);
s32 TickOutwardScatterPreset(void *task, f32 dt);
s32 TickInwardHalfScatterPreset(void *task, f32 dt);
s32 TickRandomHeadingPreset(void *task, f32 dt);
s32 TickRandomHeadingPresetB(void *task, f32 dt);
void InitScatterPreset(void **owner, TaskParticle *record);
void InitScatterPresetCopy(void **owner, TaskParticle *record);
void InitPlayerChasePreset(void **owner, TaskParticle *record);
void InitInwardScatterPreset(void **owner, TaskParticle *record);
void InitOutwardScatterPreset(void **owner, TaskParticle *record);
void InitInwardHalfScatterPreset(void **owner, TaskParticle *record);
void InitRandomHeadingPreset(void **owner, TaskParticle *record);
void InitRandomHeadingPresetB(void **owner, TaskParticle *record);
void ConfigureScatterEffect32(void *task);
void ConfigureScatterEffect128(void *task);
void ConfigureScatterEffect32Copy(void *task);
void ConfigureScatterEffect128Copy(void *task);
void ConfigurePlayerChaseEffect(void *task);
void ConfigureInwardScatterEffect(void *task);
void ConfigureOutwardScatterEffect(void *task);
void ConfigureInwardHalfScatterEffect(void *task);
void ConfigureRandomHeadingEffect(void *task);
void ConfigureRandomHeadingEffectB(void *task);

#endif
