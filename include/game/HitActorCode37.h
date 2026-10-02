#ifndef GAME_FN_80087B0C_H
#define GAME_FN_80087B0C_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* Subtype hit handler, called by game/DispatchActorHit.c's dispatcher with the
 * same triple every subtype handler there takes; `moverPos` is never read. */
BOOL HitActorCode37(Actor *target, Actor *mover, void *moverPos);

#endif
