#ifndef GAME_FN_80076B48_H
#define GAME_FN_80076B48_H

#include <dolphin/types.h>

/* Landed (game/sweep/sweep_80076B48.c) - byte-exact, always returns 0.
 * Sole confirmed caller: game/DispatchActorHit.c's own dispatch (subtype
 * case 0x2E), called with NO arguments - the only subtype handler in
 * that dispatcher that doesn't take (target, mover, moverPos). */
s32 HitActorCode2E(void);

#endif
