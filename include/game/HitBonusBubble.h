#ifndef GAME_HITBONUSBUBBLE_H
#define GAME_HITBONUSBUBBLE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Pops a bonus bubble (the hit handler of codes 0x1F, 0x25 and 0x42): scores
 * it against the level's combo, runs its event and plays the pop sound. Only
 * `target` is read. */
s32 HitBonusBubble(Actor *target, Actor *mover, Vec *moverPos);

#endif
