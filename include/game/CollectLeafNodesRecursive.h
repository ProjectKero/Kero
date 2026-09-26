#ifndef _GAME_COLLECTLEAFNODESRECURSIVE
#define _GAME_COLLECTLEAFNODESRECURSIVE

#include <dolphin/types.h>
#include "game/RenderOctreeNode.h"

u64 CollectLeafNodesRecursive(RenderOctreeNode *node, RenderOctreeNode **listHead);

#endif
