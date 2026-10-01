#ifndef GAME_PARTICLEEFFECTPRESETS_H
#define GAME_PARTICLEEFFECTPRESETS_H

#include <dolphin/types.h>
#include "game/ParticleTask.h"

/* Particle effect presets. Each effect task is made of a task init (sets the
 * task's flags, lifetime and size ranges), a tick (TickPresetEmitter inlined
 * with the effect's preset) and the preset itself, which fills in every
 * particle the tick starts. The records the presets fill are TaskParticles
 * seen as f32[28]. */

s32 fn_80088388(ParticleTask *task, f32 dt);
s32 fn_8008880C(ParticleTask *task, f32 dt);
s32 fn_80088C90(ParticleTask *task, f32 dt);
s32 fn_80089068(ParticleTask *task, f32 dt);
s32 fn_8008951C(ParticleTask *task, f32 dt);
s32 fn_800899C8(ParticleTask *task, f32 dt);
s32 fn_80089E84(ParticleTask *task, f32 dt);
s32 fn_8008A218(ParticleTask *task, f32 dt);
void InitScatterPreset(void **owner, f32 *record);
void InitScatterPresetCopy(void **owner, f32 *record);
void fn_80088F08(void **owner, f32 *record);
void fn_800893C0(void **owner, f32 *record);
void fn_80089870(void **owner, f32 *record);
void fn_80089D24(void **owner, f32 *record);
void InitRandomHeadingPreset(void **owner, f32 *record);
void InitRandomHeadingPresetB(void **owner, f32 *record);
void fn_80088680(void *task);
void fn_800886B0(void *task);
void fn_80088B04(void *task);
void fn_80088B34(void *task);
void fn_80088ED8(void *task);
void fn_80089390(void *task);
void fn_80089840(void *task);
void fn_80089CF4(void *task);
void fn_8008A130(void *task);
void fn_8008A4CC(void *task);

#endif
