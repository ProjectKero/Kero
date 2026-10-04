#ifndef GAME_ALLOCPARTICLETASK_H
#define GAME_ALLOCPARTICLETASK_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Allocates a task of the particle kind `kind` (g_particleTaskKinds) with `count`
 * particles, starting at `initPos`, whose bounds are `bounds`; returns it.
 * `unused` is the carrier actor, which the body never reads. */
struct ParticleTask *AllocParticleTask(Actor *unused, s32 kind, s32 count, Vec *initPos, Actor *bounds);

#endif
