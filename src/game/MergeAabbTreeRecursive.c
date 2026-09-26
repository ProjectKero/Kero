#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/MergeAabbTreeRecursive.h"
#include "game/fn_8012C5C4.h"

/**
 * @note Address: 0x800B21B4
 * @note Size: 0x618
 *
 * Walks the sibling chain starting at `node`, merging each node's bounds
 * into `parent`'s extents and propagating flag bits 0x800100 up to it.
 * Nodes in tree state 8 are skipped; branches (state 2) are visited both
 * before and after the merge. `node` is never NULL: every caller checks the
 * child pointer first. MWCC inlines the recursion two levels deep, so
 * retail's body holds seven copies of the loop and eight real calls.
 */
void MergeAabbTreeRecursive(CollisionNode *parent, CollisionNode *node) {
    u32 flags;

    do {
        switch (node->treeState) {
        case 8:
            break;
        case 2:
            if (node->child != NULL) {
                MergeAabbTreeRecursive(node, node->child);
            }
        case 3:
        default:
            if (!(node->flags & 0x20100040) && parent->extentMin.x <= parent->extentMax.x &&
                parent->extentMin.y <= parent->extentMax.y && parent->extentMin.z <= parent->extentMax.z) {
                fn_8012C5C4(node, &parent->extentMin, &parent->extentMax);
            }
            if (node->child != NULL) {
                MergeAabbTreeRecursive(node, node->child);
            }
            flags = node->flags & 0x800100;
            if (flags != 0) {
                parent->flags |= flags;
            }
            break;
        }
        node = node->next;
    } while (node != NULL);
}
