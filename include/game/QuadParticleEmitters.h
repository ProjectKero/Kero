#ifndef GAME_QUADPARTICLEEMITTERS_H
#define GAME_QUADPARTICLEEMITTERS_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/QuadParticleTask.h"
#include "game/Scene.h"
#include "game/ParticleTask.h"
#include "game/ParticleTasks.h"
#include <dolphin/mtx.h>
#include "game/ParticleEmitter.h"

struct ParticleTask;

struct QuadParticleTask;

struct ParticleEmitter;

/* The emitter callback of the boxed ParticleTask the event handlers build with
 * AllocParticleTask (see UpdateParticleEmitter for the usual one). */
s32 UpdateParticleBoxEmitter(struct ParticleTask *task, f32 dt);

void DrawParticleQuads(SceneView *view, Actor *node, QuadParticleTask *item);

/* The emitter tick of a QuadParticleTask (see AllocParticleTask). */
s32 UpdateQuadParticleEmitter(struct QuadParticleTask *task, f32 dt);

/* Steps its particles; AllocParticleTask takes it as userData too. */
s32 StepQuadParticles(struct QuadParticleTask *task, f32 dt);

void DrawParticleTaskQuads(struct SceneView *view, Actor *node, void *item);

s32 SetParticleQuadBlendState(void *ctx);

/* The emitter callback of the delayed emitters the event handlers build
 * (steps the particles and starts new ones once `delay` has run out). */
s32 UpdateDelayedEmitter(struct ParticleEmitter *emitter, f32 dt);

/* Steps every live particle by `dt` seconds; returns how many were live. */
s32 UpdateEmitterParticles(ParticleEmitter *emitter, f32 dt);

/* (0, -9.8, 0): the direction a QuadParticle's gravity pulls its direction toward. */
extern Vec g_quadParticleGravity;

#endif
