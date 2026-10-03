#ifndef GAME_HITACTORCODE2E_H
#define GAME_HITACTORCODE2E_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Landed (game/sweep/sweep_80076B48.c) - byte-exact, always returns 0.
 * Sole confirmed caller: game/DispatchActorHit.c's own dispatch (subtype
 * case 0x2E), called with NO arguments - the only subtype handler in
 * that dispatcher that doesn't take (target, mover, moverPos). */
s32 HitActorCode2E(Actor *target, Actor *mover, Vec *moverPos);

#endif
