#ifndef GAME_ACTORSLOTS_H
#define GAME_ACTORSLOTS_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/DolphinRuntimeState.h"

/* The scene's actor slots are 1-based: a slot number is g_actorTable's index plus one
 * (Actor::renderSlot, script actor handles, level templates' packedSlot). */

/* The actor in `slot`. */
static inline Actor *ActorInSlot(s32 slot) {
    return g_actorTable[slot - 1];
}

/* Registers `actor` in `slot`. */
static inline void SetActorInSlot(s32 slot, Actor *actor) {
    g_actorTable[slot - 1] = actor;
}

#endif
