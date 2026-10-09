#ifndef GAME_SWEEP_DATA_TICKMAMMOTHEVENT_H
#define GAME_SWEEP_DATA_TICKMAMMOTHEVENT_H

#include <dolphin/types.h>
#include "game/Actor.h"

/* Real 2-arg signature (r3=a, a raw ctx whose own +0x4 float is a delta
 * time; r4=self, an Actor* whose own extraData drives the state
 * machine) - see game/TickMammothEvent.c's own doc comment. Referenced
 * here only as its switch table's case addresses. */
void TickMammothEvent(void *a, Actor *self);

#endif
