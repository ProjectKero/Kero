#ifndef GAME_COLLECTSWEEPQUERYNODES_H
#define GAME_COLLECTSWEEPQUERYNODES_H

#include <dolphin/types.h>
#include "game/SweepQuery.h"

/* Fills query->hits with the nodes that touch the query's oriented box; returns
 * whether there are any. */
s32 CollectSweepQueryNodes(SweepQuery *query);

#endif
