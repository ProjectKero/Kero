#ifndef GAME_DRAWPLAYERMARKERBILLBOARD_H
#define GAME_DRAWPLAYERMARKERBILLBOARD_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/GameState.h"

struct LevelData;
struct Actor;
void DrawPlayerMarkerBillboard(struct LevelData *level, struct Actor *actor, s32 playerIndex);

/* Allocates a task of the particle kind `kind` (g_particleTaskKinds) with `count`
 * particles, starting at `initPos`, whose bounds are `bounds`; returns it.
 * `unused` is the carrier actor, which the body never reads. */
struct ParticleEmitter *AllocParticleTaskFromPreset(Actor *unused, s32 kind, s32 count, Vec *initPos, Actor *bounds);

#endif
