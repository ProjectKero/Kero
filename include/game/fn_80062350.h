#ifndef GAME_FN_80062350
#define GAME_FN_80062350

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* A hit handler, the same (target, mover, moverPos) triple DispatchActorHit hands every
 * subtype; it only reads `target`. */
s32 fn_80062350(Actor *target, Actor *mover, Vec *moverPos);

#endif
