#ifndef GAME_FN_8008EBF0_H
#define GAME_FN_8008EBF0_H

#include <dolphin/types.h>

/* Not yet landed - still a fully unclaimed asm blob. Subtype hit
 * handler, real call shape confirmed at game/DispatchActorHit.c's own
 * dispatch: `HitActorCode3A(target, mover, moverPos)`, same triple every
 * other subtype handler in that dispatcher takes. */
s32 HitActorCode3A(void *target, void *mover, void *moverPos);

#endif
