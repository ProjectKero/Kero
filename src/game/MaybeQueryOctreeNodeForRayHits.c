#include <dolphin/types.h>
#include "game/OctreeNode.h"

/**
 * @note Address: 0x800C711C
 * @note Size: 0x3AC
 *
 * Returns the OR of fn_800C74C8's mesh test over every leaf below `node`
 * whose box overlaps `query`'s bounding box (center +/- radius). MWCC
 * inlines the recursion three levels deep.
 */
s32 MaybeQueryOctreeNodeForRayHits(OctreeNode *node, RayQuery *query) {
    s32 result;
    s32 i;
    f32 radius;

    if (node->isLeaf != 0) {
        return fn_800C74C8(node, query);
    }
    radius = query->radius;
    result = 0;
    for (i = 0; i < 8; i++) {
        OctreeNode *child = node->children[i];

        if (child != NULL && query->center.x + radius >= child->extentMin[0] &&
            query->center.x - radius <= child->extentMax[0] &&
            query->center.y + radius >= child->extentMin[1] &&
            query->center.y - radius <= child->extentMax[1] &&
            query->center.z + radius >= child->extentMin[2] &&
            query->center.z - radius <= child->extentMax[2]) {
            result |= MaybeQueryOctreeNodeForRayHits(child, query);
        }
    }
    return result;
}
