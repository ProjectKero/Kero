#ifndef GAME_UPDATEPARTICLEEMITTER_H
#define GAME_UPDATEPARTICLEEMITTER_H

#include <dolphin/types.h>

/* Runs a ParticleTask as an emitter: steps its particles and starts the new
 * ones it owes this frame. Returns 0 if the task's own tick ended it, 1
 * otherwise. */
s32 UpdateParticleEmitter(struct ParticleTask *task, f32 dt);

#endif
