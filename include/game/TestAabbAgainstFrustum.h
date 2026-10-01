#ifndef GAME_TESTAABBAGAINSTFRUSTUM_H
#define GAME_TESTAABBAGAINSTFRUSTUM_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CollisionNode.h"

/* Whether any of the 8 world-space `corners` (a BuildAabbCorners result) is
 * inside the node's own box: 0 when all of them lie outside one face of it. */
s32 TestAabbAgainstFrustum(CollisionNode *node, Vec *corners);

#endif
