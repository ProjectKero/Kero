#ifndef GAME_UPDATEQUADPARTICLEEMITTER_H
#define GAME_UPDATEQUADPARTICLEEMITTER_H

#include <dolphin/types.h>

/* The emitter tick of a QuadParticleTask (see AllocTask). */
s32 UpdateQuadParticleEmitter(void *task, f32 dt);

/* Steps its particles; AllocTask takes it as userData too. */
s32 StepQuadParticles(struct QuadParticleTask *task, f32 dt);

#endif
