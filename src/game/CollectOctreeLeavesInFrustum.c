#include <dolphin/types.h>
#include "game/CollectLeafNodesRecursive.h"
#include "game/CollectOctreeLeavesInFrustum.h"
#include "game/PlaneOutcode.h"

/**
 * @note Address: 0x800A76FC
 * @note Size: 0x274
 *
 * Tests `node`'s box against the view's six planes. Fully inside: collects
 * every leaf below it. Partly inside: a leaf is collected directly, a branch
 * recurses into its children. Outside: nothing. Returns the OR of the
 * collected leaves' masks.
 *
 * NonMatching: retail materializes the isLeaf test as a 0/1 value before
 * branching (two extra instructions), and assigns allOutside and the corner
 * pointer the other way round.
 */
u64 CollectOctreeLeavesInFrustum(ViewFrustum *view, RenderOctreeNode *node, RenderOctreeNode **listHead) {
    Vec corners[8];
    s32 anyOutside;
    s32 i;
    s32 allOutside;
    s32 side;
    u64 mask;

    anyOutside = 0;
    allOutside = 0x3F;
    corners[0].x = node->min.x;
    corners[0].y = node->max.y;
    corners[0].z = node->max.z;
    corners[1].x = node->max.x;
    corners[1].y = node->max.y;
    corners[1].z = node->max.z;
    corners[2].x = node->max.x;
    corners[2].y = node->max.y;
    corners[2].z = node->min.z;
    corners[3].x = node->min.x;
    corners[3].y = node->max.y;
    corners[3].z = node->min.z;
    corners[4].x = node->min.x;
    corners[4].y = node->min.y;
    corners[4].z = node->max.z;
    corners[5].x = node->max.x;
    corners[5].y = node->min.y;
    corners[5].z = node->max.z;
    corners[6].x = node->max.x;
    corners[6].y = node->min.y;
    corners[6].z = node->min.z;
    corners[7].x = node->min.x;
    corners[7].y = node->min.y;
    corners[7].z = node->min.z;
    for (i = 0; i < 8; i++) {
        s32 code = ComputePointPlaneOutcode(&corners[i].x, 6, view->planes);

        allOutside &= code;
        anyOutside |= code;
    }
    if (anyOutside == 0) {
        side = 1;
    } else if (allOutside != 0) {
        side = -1;
    } else {
        side = 0;
    }

    switch (side) {
    case 1:
        return CollectLeafNodesRecursive(node, listHead);
    case 0:
        if (node->isLeaf != 0) {
            node->next = *listHead;
            *listHead = node;
            return node->mask;
        }
        mask = 0;
        if (node->children[0] != NULL) {
            mask |= CollectOctreeLeavesInFrustum(view, node->children[0], listHead);
        }
        if (node->children[1] != NULL) {
            mask |= CollectOctreeLeavesInFrustum(view, node->children[1], listHead);
        }
        if (node->children[2] != NULL) {
            mask |= CollectOctreeLeavesInFrustum(view, node->children[2], listHead);
        }
        if (node->children[3] != NULL) {
            mask |= CollectOctreeLeavesInFrustum(view, node->children[3], listHead);
        }
        if (node->children[4] != NULL) {
            mask |= CollectOctreeLeavesInFrustum(view, node->children[4], listHead);
        }
        if (node->children[5] != NULL) {
            mask |= CollectOctreeLeavesInFrustum(view, node->children[5], listHead);
        }
        if (node->children[6] != NULL) {
            mask |= CollectOctreeLeavesInFrustum(view, node->children[6], listHead);
        }
        if (node->children[7] != NULL) {
            mask |= CollectOctreeLeavesInFrustum(view, node->children[7], listHead);
        }
        return mask;
    default:
        return 0;
    }
}
