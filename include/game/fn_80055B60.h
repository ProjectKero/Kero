#ifndef GAME_FN_80055B60
#define GAME_FN_80055B60

#include <dolphin/types.h>
#include "game/Actor.h"

/* Fills the particle pool table[index] (a BurstPool, at table+0x68+index*4)
 * from the point list of `actor`'s shape. */
void fn_80055B60(void *table, s32 index, Actor *actor);

#endif
