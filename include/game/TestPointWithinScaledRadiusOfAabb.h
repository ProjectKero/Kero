#ifndef GAME_TESTPOINTWITHINSCALEDRADIUSOFAABB_H
#define GAME_TESTPOINTWITHINSCALEDRADIUSOFAABB_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

/* Whether the node's position, taken through `toLocal`, is within the node's
 * scaled shape radius of the box `box` (its minimum, then its maximum). */
s32 TestPointWithinScaledRadiusOfAabb(Actor *node, Vec *box, Mtx44 toLocal);

#endif
