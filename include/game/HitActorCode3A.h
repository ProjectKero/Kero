#ifndef GAME_HITACTORCODE3A_H
#define GAME_HITACTORCODE3A_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Hit handler of a code 0x3A actor; DispatchActorHit passes (target, mover,
 * moverPos) to every subtype's handler, this one ignores the position. */
s32 HitActorCode3A(Actor *target, Actor *mover, Vec *moverPos);

#endif
