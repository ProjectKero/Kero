#ifndef _GAME_HITTOWERBONUSBUBBLE
#define _GAME_HITTOWERBONUSBUBBLE

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* A hit handler (target, mover, moverPos): HitBonusBubble runs on `target` when it is lower than `mover`. */
s32 HitTowerBonusBubble(Actor *target, Actor *mover, Vec *moverPos);

#endif
