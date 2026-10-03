#ifndef GAME_HITACTORCODE35_H
#define GAME_HITACTORCODE35_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

s32 HitActorCode35(Actor *target, Actor *mover, Vec *moverPos);
void TickActorCode35(void *a, Actor *self);

#endif
