#ifndef GAME_FN_80087B0C_H
#define GAME_FN_80087B0C_H

#include <dolphin/types.h>

/* Not yet landed - still a fully unclaimed asm blob. Subtype hit
 * handler, real call shape confirmed at game/fn_8003E43C.c's own
 * dispatch: `fn_80087B0C(target, mover, moverPos)`, same triple every
 * other subtype handler in that dispatcher takes. */
s32 fn_80087B0C(void *target, void *mover, void *moverPos);

#endif
