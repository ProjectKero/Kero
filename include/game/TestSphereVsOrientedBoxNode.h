#ifndef GAME_TESTSPHEREVSORIENTEDBOXNODE_H
#define GAME_TESTSPHEREVSORIENTEDBOXNODE_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Whether the 8 world-space `corners` of a box touch the node's sphere shape. */
s32 TestSphereVsOrientedBoxNode(Actor *node, Vec *corners);

#endif
