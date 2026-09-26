#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CollectGroundProbeLeavesInBox.h"
#include "game/fn_800CA24C.h"

/**
 * @note Address: 0x800CA1DC
 * @note Size: 0x70
 *
 * AABB overlap test: `box` is 6 floats (min.xyz, max.xyz). Inline, so
 * CollectGroundProbeLeavesInBox inlines it and MWCC emits the out-of-line
 * copy, which the walker's deepest inlined level calls, right after it.
 */
inline BOOL CheckAabbOverlap(f32 *box, f32 *otherMin, f32 *otherMax) {
    if (box[0] > otherMax[0] || box[1] > otherMax[1] || box[2] > otherMax[2] || box[3] < otherMin[0] ||
        box[4] < otherMin[1] || box[5] < otherMin[2]) {
        return FALSE;
    }
    return TRUE;
}

/**
 * @note Address: 0x800C9F34
 * @note Size: 0x2A8
 *
 * Pushes every leaf below `children` whose box overlaps `box` onto
 * `*listHead` (linked through `next`). MWCC inlines the recursion three
 * levels deep.
 */
void CollectGroundProbeLeavesInBox(GroundProbeTreeNode **children, Vec *box, GroundProbeTreeNode **listHead) {
    GroundProbeTreeNode *node;
    s32 i;

    for (i = 0; i < 8; i++) {
        node = children[i];
        if (node != NULL && CheckAabbOverlap((f32 *) box, (f32 *) &node->boxMin, (f32 *) &node->boxMax)) {
            if (node->isLeaf != 0) {
                node->next = *listHead;
                *listHead = node;
            } else {
                CollectGroundProbeLeavesInBox(node->children, box, listHead);
            }
        }
    }
}

/**
 * @note Address: 0x800CA24C
 * @note Size: 0xC4
 *
 * Returns the list of ground-probe leaves overlapping the box spanned by
 * the two points `ptA` and `ptB`, in either order.
 */
GroundProbeTreeNode *fn_800CA24C(GroundProbeTreeNode **root, Vec *ptA, Vec *ptB) {
    Vec box[2];
    Vec *min = &box[0];
    Vec *max = &box[1];
    GroundProbeTreeNode *list = NULL;

    *min = *ptA;
    *max = *ptB;
    if (min->x > max->x) {
        min->x = ptB->x;
        max->x = ptA->x;
    }
    if (min->y > max->y) {
        min->y = ptB->y;
        max->y = ptA->y;
    }
    if (min->z > max->z) {
        min->z = ptB->z;
        max->z = ptA->z;
    }
    CollectGroundProbeLeavesInBox(root, box, &list);
    return list;
}
