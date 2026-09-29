#ifndef GAME_FN_80078C4C_H
#define GAME_FN_80078C4C_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* Subtype hit handler, called by game/fn_8003E43C.c's dispatcher with the
 * same triple every subtype handler there takes; `moverPos` is never read. */
BOOL fn_80078C4C(Actor *target, Actor *mover, void *moverPos);

#endif
