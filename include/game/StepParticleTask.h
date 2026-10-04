#ifndef GAME_STEPPARTICLETASK_H
#define GAME_STEPPARTICLETASK_H

#include <dolphin/types.h>

/* The tick of a ParticleTask (see AllocTask): steps every live particle by
 * `dt` seconds and grows the task's bounds to hold them. Returns how many
 * were stepped. */
s32 StepParticleTask(struct ParticleTask *task, f32 dt);

#endif
