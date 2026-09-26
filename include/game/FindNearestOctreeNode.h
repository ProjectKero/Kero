#ifndef GAME_FINDNEARESTOCTREENODE
#define GAME_FINDNEARESTOCTREENODE

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/OctreeNode.h"

typedef struct FoundNodeResult {
    void *found;
    f32 dist;
    u16 kind;
} FoundNodeResult;

/* FindNearestOctreeNode: real signature confirmed via disasm (self, a 3-float point
 * record, and a caller-owned out-record matching the {found, dist, kind}
 * shape read back below). Recursive octree nearest-node search - see
 * game/FindNearestOctreeNode.c's own doc comment. */
s32 FindNearestOctreeNode(OctreeNode *node, Vec *point, FoundNodeResult *out);

#endif
