#ifndef GAME_HITACTORCODE16_H
#define GAME_HITACTORCODE16_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* The subtype hit handler in game/DispatchActorHit.c's `(target, mover,
 * moverPos)` shape; `moverPos` is never read. */
s32 HitActorCode16(Actor *target, Actor *mover, Vec *moverPos);

#endif
