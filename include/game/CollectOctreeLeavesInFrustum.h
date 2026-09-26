#ifndef _GAME_COLLECTOCTREELEAVESINFRUSTUM
#define _GAME_COLLECTOCTREELEAVESINFRUSTUM

#include <dolphin/types.h>
#include "game/RenderOctreeNode.h"
#include "game/ViewFrustum.h"

u64 CollectOctreeLeavesInFrustum(ViewFrustum *view, RenderOctreeNode *node, RenderOctreeNode **listHead);

#endif
