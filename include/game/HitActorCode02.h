#ifndef GAME_FN_80085AD4_H
#define GAME_FN_80085AD4_H

#include <dolphin/types.h>

/* Not yet landed - still a fully unclaimed asm blob. Subtype hit
 * handler, real call shape confirmed at game/DispatchActorHit.c's own
 * dispatch: `HitActorCode02(target, mover, moverPos)`, same triple every
 * other subtype handler in that dispatcher takes. */
s32 HitActorCode02(void *target, void *mover, void *moverPos);

#endif
