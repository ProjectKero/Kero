#ifndef GAME_FN_8004ED54_H
#define GAME_FN_8004ED54_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* Subtype 0x11 hit handler, dispatched by game/fn_8003E43C.c's
 * `fn_8004ED54(target, mover, moverPos)`, same triple every other subtype
 * handler in that dispatcher takes. */
s32 fn_8004ED54(Actor *target, Actor *mover, void *moverPos);

#endif
