#ifndef _GAME_COMPAREANDTRIGGERHEIGHT
#define _GAME_COMPAREANDTRIGGERHEIGHT

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* A hit handler (target, mover, moverPos): HitComboTarget runs on `target` when it is lower than `mover`. */
s32 CompareAndTriggerHeight(Actor *target, Actor *mover, Vec *moverPos);

#endif
