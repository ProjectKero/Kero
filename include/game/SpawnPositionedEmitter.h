#ifndef GAME_SPAWNPOSITIONEDEMITTER_H
#define GAME_SPAWNPOSITIONEDEMITTER_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* Spawns a positioned emitter actor (type 8, kind 0x1D) at (x, y, z) from `parent`. */
Actor *SpawnPositionedEmitter(Actor *parent, f32 x, f32 y, f32 z);

#endif
