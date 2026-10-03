#ifndef GAME_SETTLEYONGROUND_H
#define GAME_SETTLEYONGROUND_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Moves `actor` to `*pos`, adjusted against the level's collision; `pos`
 * (the actor's own pos, or where it wants to go) receives the result. */
void SettleYOnGround(Actor *actor, Vec *pos);

#endif
