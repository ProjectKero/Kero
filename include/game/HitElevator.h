#ifndef GAME_HITELEVATOR_H
#define GAME_HITELEVATOR_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Hit handler of an Elevator (code 0x3A); DispatchActorHit passes (target, mover,
 * moverPos) to every subtype's handler, this one ignores the position. */
s32 HitElevator(Actor *target, Actor *mover, Vec *moverPos);

#endif
