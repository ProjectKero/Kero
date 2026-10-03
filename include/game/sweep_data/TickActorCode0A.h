#ifndef GAME_SWEEP_DATA_FN_8004DB6C
#define GAME_SWEEP_DATA_FN_8004DB6C

#include <dolphin/types.h>
#include "game/Actor.h"

/* Real 2-arg signature (r3=a, a raw ctx whose own +0x4 float is a delta
 * time; r4=self, an Actor* whose own extraData drives the state
 * machine) - see game/TickActorCode0A.c's own doc comment. Only ever
 * address-taken here (jumptable_TickActorCode0A's own entries, as raw
 * TickActorCode0A+offset case bodies), never called directly from this
 * file. */
void TickActorCode0A(void *a, Actor *self);

#endif
