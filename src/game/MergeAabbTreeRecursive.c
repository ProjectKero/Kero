#include <dolphin/types.h>
#include <stddef.h>

#include "game/Actor.h"
#include "game/MergeAabbTreeRecursive.h"
#include "game/ClassifyAabbCorners.h"

/**
 * @note Address: 0x800B21B4
 * @note Size: 0x618
 * @note Match: 100%
 *
 * Walks the sibling chain starting at `node`, merging each node's bounds
 * into `parent`'s extents and propagating flag bits 0x800100 up to it.
 * Nodes in tree state 8 are skipped; branches (state 2) are visited both
 * before and after the merge. `node` is never NULL: every caller checks the
 * child pointer first. MWCC inlines the recursion two levels deep, so
 * retail's body holds seven copies of the loop and eight real calls.
 */
void MergeAabbTreeRecursive(Actor *parent, Actor *node) {
    u32 flags;

    do {
        switch (node->type) {
        case ACTOR_TYPE_ANIMATION:
            break;
        case ACTOR_TYPE_BRANCH:
            if (node->child != NULL) {
                MergeAabbTreeRecursive(node, node->child);
            }
        case ACTOR_TYPE_SHAPE:
        default:
            if (!(node->flags & (ACTOR_FLAG_DISABLED | ACTOR_FLAG_DYNAMIC | ACTOR_FLAG_HIDDEN)) && parent->extentMin.x <= parent->extentMax.x &&
                parent->extentMin.y <= parent->extentMax.y && parent->extentMin.z <= parent->extentMax.z) {
                ResolveNodeAabb(node, &parent->extentMin, &parent->extentMax);
            }
            if (node->child != NULL) {
                MergeAabbTreeRecursive(node, node->child);
            }
            flags = node->flags & (ACTOR_FLAG_HAS_EVENT | ACTOR_FLAG_STEPPABLE);
            if (flags != 0) {
                parent->flags |= flags;
            }
            break;
        }
        node = node->next;
    } while (node != NULL);
}
