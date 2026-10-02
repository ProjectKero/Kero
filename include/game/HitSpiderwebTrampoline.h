#ifndef GAME_FN_80085AD4_H
#define GAME_FN_80085AD4_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Not yet landed - still a fully unclaimed asm blob. Subtype hit
 * handler, real call shape confirmed at game/DispatchActorHit.c's own
 * dispatch: `HitSpiderwebTrampoline(target, mover, moverPos)`, same triple every
 * other subtype handler in that dispatcher takes. */
s32 HitSpiderwebTrampoline(Actor *target, Actor *mover, Vec *moverPos);

#endif
