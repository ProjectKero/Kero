#ifndef _GAME_QUERYCOLLISIONTREERANGE
#define _GAME_QUERYCOLLISIONTREERANGE

#include <dolphin/types.h>
#include "game/CollisionNode.h"

CollisionNode *QueryCollisionTreeRange(CollisionNode *node, f32 *boxMin, f32 *boxMax, s32 mask);

#endif
