#ifndef _GAME_COLLECTOCTREELEAVESINFRUSTUM
#define _GAME_COLLECTOCTREELEAVESINFRUSTUM

#include <dolphin/types.h>
#include "game/OctreeNode.h"
#include "game/Scene.h"

u64 CollectOctreeLeavesInFrustum(SceneView *view, OctreeNode *node, OctreeNode **listHead);
void DrawOctreeMesh(OctreeRoot *root, SceneView *view);

#endif
