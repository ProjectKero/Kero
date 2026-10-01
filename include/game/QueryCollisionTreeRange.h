#ifndef _GAME_QUERYCOLLISIONTREERANGE
#define _GAME_QUERYCOLLISIONTREERANGE

#include <dolphin/types.h>
#include "game/Actor.h"

Actor *QueryCollisionTreeRange(Actor *node, f32 *boxMin, f32 *boxMax, s32 mask);
BOOL IsCollisionNodeEnabled(Actor *node);
BOOL TestCollisionNodeAabbOverlap(Actor *node, f32 *boxMin, f32 *boxMax);

#endif
