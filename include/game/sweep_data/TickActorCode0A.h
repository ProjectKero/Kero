#ifndef GAME_SWEEP_DATA_TICKACTORCODE0A_H
#define GAME_SWEEP_DATA_TICKACTORCODE0A_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* Real 2-arg signature (r3=a, a raw ctx whose own +0x4 float is a delta
 * time; r4=self, an Actor* whose own extraData drives the state
 * machine) - see game/TickActorCode0A.c's own doc comment. Referenced
 * here only as its switch table's case addresses. */
void TickActorCode0A(void *a, Actor *self);

#endif
