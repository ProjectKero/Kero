#ifndef GAME_FILLBURSTPOOLFROMSHAPE
#define GAME_FILLBURSTPOOLFROMSHAPE

#include <dolphin/types.h>
#include "game/Actor.h"

/* Fills the particle pool table[index] (a BurstPool, at table+0x68+index*4)
 * from the point list of `actor`'s shape. */
void FillBurstPoolFromShape(void *table, s32 index, Actor *actor);

#endif
