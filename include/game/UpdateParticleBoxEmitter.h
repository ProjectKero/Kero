#ifndef GAME_UPDATEPARTICLEBOXEMITTER_H
#define GAME_UPDATEPARTICLEBOXEMITTER_H

#include <dolphin/types.h>

/* The emitter callback of the boxed ParticleTask the event handlers build with
 * AllocTask (see UpdateParticleEmitter for the usual one). */
s32 UpdateParticleBoxEmitter(void *task, f32 dt);

#endif
