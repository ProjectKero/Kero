#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/FindNearestOctreeNode.h"
#include "game/OctreeNode.h"
#include "game/FindLeafGroundHeight.h"
#include "game/fabsf.h"

/**
 * @note Address: 0x800CAFAC
 * @note Size: 0x448
 *
 * Finds the leaf node below `node` (via FindLeafGroundHeight) whose result is
 * closest in height to `point`, testing only children whose XZ extent
 * contains `point`. Returns whether one was found; `out` holds it. MWCC
 * inlines the recursion three levels deep.
 */
s32 FindNearestOctreeNode(OctreeNode *node, Vec *point, FoundNodeResult *out) {
    FoundNodeResult tmp;
    s32 found;
    s32 i;

    if (OCTREE_IS_LEAF(node)) {
        return FindLeafGroundHeight(node, point, out);
    }
    found = 0;
    tmp.dist = out->dist;
    for (i = 0; i < 8; i++) {
        OctreeNode *child = node->children[i];

        if (child != NULL && point->x >= child->extentMin[0] && point->x <= child->extentMax[0] &&
            point->z >= child->extentMin[2] && point->z <= child->extentMax[2] &&
            FindNearestOctreeNode(child, point, &tmp) && fabsf(tmp.dist - point->y) < fabsf(out->dist - point->y)) {
            found = 1;
            *out = tmp;
        }
    }
    return found;
}
