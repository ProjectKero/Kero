#ifndef GAME_BUILDOCTREE_H
#define GAME_BUILDOCTREE_H

#include <dolphin/types.h>
#include "game/OctreeNode.h"

void fn_800A7CF8(OctreeNode *root, OctreeNode *node, u32 faceCount, u8 *faces, u32 count388, u8 *data388);
BOOL BuildOctree(OctreeNode *root);
void LinkOctreeNode(OctreeNode *root, OctreeNode *node, OctreeVertex *vertices);

#endif
