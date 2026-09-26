#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/FindNearestOctreeNode.h"
#include "game/OctreeNode.h"
#include "game/fn_800CB3FC.h"

/**
 * @note Address: 0x800CB3F4
 * @note Size: 0x8
 *
 * Inline: FindNearestOctreeNode inlines it into all but its deepest
 * recursion level, and MWCC emits this out-of-line copy (which other files
 * call) right after it.
 */
inline f32 fabsf(register f32 x) {
#ifdef __MWERKS__ // clang-format off
    asm { ps_abs x, x }
#endif // clang-format on
    return x;
}

/**
 * @note Address: 0x800CAFAC
 * @note Size: 0x448
 *
 * Finds the leaf node below `node` (via fn_800CB3FC) whose result is
 * closest in height to `point`, testing only children whose XZ extent
 * contains `point`. Returns whether one was found; `out` holds it. MWCC
 * inlines the recursion three levels deep.
 */
s32 FindNearestOctreeNode(OctreeNode *node, Vec *point, FoundNodeResult *out) {
    FoundNodeResult tmp;
    s32 found;
    s32 i;

    if (OCTREE_IS_LEAF(node)) {
        return fn_800CB3FC(node, point, out);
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
