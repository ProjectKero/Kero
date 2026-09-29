#ifndef GAME_COLLECTAABBNODESALONGCLIPPEDSEGMENT_H
#define GAME_COLLECTAABBNODESALONGCLIPPEDSEGMENT_H

#include <dolphin/types.h>
#include "game/SweepQuery.h"

s32 CollectAabbNodesAlongClippedSegment(SweepQuery *query, CollisionNode *listHead, f32 *segA, f32 *segB);

#endif
