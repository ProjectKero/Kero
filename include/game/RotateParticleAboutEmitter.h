#ifndef GAME_ROTATEPOSITIONVELOCITYBYFIXEDANGLE_H
#define GAME_ROTATEPOSITIONVELOCITYBYFIXEDANGLE_H

#include <dolphin/types.h>
#include "game/ParticleTask.h"

/* A ParticleTask hook (see ParticleTask.hook); `dt` is not read. */
s32 RotateParticleAboutEmitter(ParticleTask *task, TaskParticle *particle, f32 dt);

#endif
