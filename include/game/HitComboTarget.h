#ifndef GAME_HITCOMBOTARGET_H
#define GAME_HITCOMBOTARGET_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* A hit handler (target, mover, moverPos), run once on a combo target: raises the level's combo counter, fires
 * the target's event and plays its sound. It only reads `target`. */
s32 HitComboTarget(Actor *target, Actor *mover, Vec *moverPos);

#endif
