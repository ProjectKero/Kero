#ifndef GAME_PARTICLEEFFECTPRESETS_H
#define GAME_PARTICLEEFFECTPRESETS_H

#include <dolphin/types.h>
#include "game/ParticleTask.h"

/* Particle effect presets. Each effect task is made of a task init (sets the
 * task's flags, lifetime and size ranges), a tick (TickPresetEmitter inlined
 * with the effect's preset) and the preset itself, which fills in every
 * particle the tick starts. The records the presets fill are TaskParticles
 * seen as f32[28]. */

s32 TickScatterPreset(void *task, f32 dt);
s32 TickScatterPresetCopy(void *task, f32 dt);
s32 TickPlayerChasePreset(void *task, f32 dt);
s32 TickInwardScatterPreset(void *task, f32 dt);
s32 TickOutwardScatterPreset(void *task, f32 dt);
s32 TickInwardHalfScatterPreset(void *task, f32 dt);
s32 TickRandomHeadingPreset(void *task, f32 dt);
s32 TickRandomHeadingPresetB(void *task, f32 dt);
void InitScatterPreset(void **owner, f32 *record);
void InitScatterPresetCopy(void **owner, f32 *record);
void InitPlayerChasePreset(void **owner, f32 *record);
void InitInwardScatterPreset(void **owner, f32 *record);
void InitOutwardScatterPreset(void **owner, f32 *record);
void InitInwardHalfScatterPreset(void **owner, f32 *record);
void InitRandomHeadingPreset(void **owner, f32 *record);
void InitRandomHeadingPresetB(void **owner, f32 *record);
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
