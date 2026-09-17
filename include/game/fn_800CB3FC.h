#ifndef GAME_FN_800CB3FC
#define GAME_FN_800CB3FC

#include <dolphin/types.h>
#include "game/FindNearestOctreeNode.h"

/* Real leaf point-vs-node test for the octree walked by
 * game/FindNearestOctreeNode.c - see game/fn_800CB3FC.c's own doc comment.
 * `node` is an OctreeNode* leaf (game/OctreeNode.h); `point` a plain 3-float
 * query position; `out` the caller-owned result record. */
s32 fn_800CB3FC(void *node, void *point, FoundNodeResult *out);

#endif
