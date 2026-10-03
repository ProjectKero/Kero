#ifndef GAME_HITACTORCODE11_H
#define GAME_HITACTORCODE11_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Subtype 0x11 hit handler, dispatched by game/DispatchActorHit.c's
 * `HitActorCode11(target, mover, moverPos)`, same triple every other subtype
 * handler in that dispatcher takes. */
s32 HitActorCode11(Actor *target, Actor *mover, Vec *moverPos);

#endif
