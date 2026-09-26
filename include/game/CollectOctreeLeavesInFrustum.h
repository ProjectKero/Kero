#ifndef _GAME_COLLECTOCTREELEAVESINFRUSTUM
#define _GAME_COLLECTOCTREELEAVESINFRUSTUM

#include <dolphin/types.h>
#include "game/RenderOctreeNode.h"
#include "game/Scene.h"

u64 CollectOctreeLeavesInFrustum(SceneView *view, RenderOctreeNode *node, RenderOctreeNode **listHead);

#endif
