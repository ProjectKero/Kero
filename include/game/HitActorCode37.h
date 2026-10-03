#ifndef GAME_HITACTORCODE37_H
#define GAME_HITACTORCODE37_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Subtype hit handler, called by game/DispatchActorHit.c's dispatcher with the
 * same triple every subtype handler there takes; `moverPos` is never read. */
BOOL HitActorCode37(Actor *target, Actor *mover, Vec *moverPos);

#endif
