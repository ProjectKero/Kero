#ifndef GAME_FN_8004ED54_H
#define GAME_FN_8004ED54_H

#include <dolphin/types.h>

/* Not yet landed - still a fully unclaimed asm blob. Subtype hit
 * handler, real call shape confirmed at game/fn_8003E43C.c's own
 * dispatch: `fn_8004ED54(target, mover, moverPos)`, same triple every
 * other subtype handler in that dispatcher takes. */
s32 fn_8004ED54(void *target, void *mover, void *moverPos);

#endif
