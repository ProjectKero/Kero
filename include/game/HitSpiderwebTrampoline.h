#ifndef GAME_HITSPIDERWEBTRAMPOLINE_H
#define GAME_HITSPIDERWEBTRAMPOLINE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Not yet landed - still a fully unclaimed asm blob. Subtype hit
 * handler, real call shape confirmed at game/DispatchActorHit.c's own
 * dispatch: `HitSpiderwebTrampoline(target, mover, moverPos)`, same triple every
 * other subtype handler in that dispatcher takes. */
s32 HitSpiderwebTrampoline(Actor *target, Actor *mover, Vec *moverPos);

#endif
