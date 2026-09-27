#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/QueryCollisionTreeRange.h"
#include "game/SharedConstants.h"
#include "game/fn_8012C5C4.h"

/* Deferred codegen emits functions in reverse source order, so the helpers
 * are defined first to land after Query, as in retail. Query inlines both
 * (and itself, two levels deep); the deepest copy calls them out of line. */
#pragma defer_codegen on

/**
 * @note Address: 0x800B7B4C
 * @note Size: 0xC8
 * @note Match: 100.00% (fuzzy)
 *
 * Whether `node`'s bounds, as resolved by fn_8012C5C4, overlap the box
 * [boxMin, boxMax].
 */
BOOL TestCollisionNodeAabbOverlap(CollisionNode *node, f32 *boxMin, f32 *boxMax) {
    f32 minSeed = lbl_8029ED5C;
    f32 maxSeed = lbl_8029ED58;
    Vec min;
    Vec max;

    min.z = min.y = min.x = minSeed;
    max.z = max.y = max.x = maxSeed;
    fn_8012C5C4(node, &min, &max);
    return !(boxMax[0] < min.x || boxMin[0] > max.x || boxMax[1] < min.y || boxMin[1] > max.y ||
             boxMax[2] < min.z || boxMin[2] > max.z);
}

/**
 * @note Address: 0x800B7B3C
 * @note Size: 0x10
 * @note Match: 100.00% (fuzzy)
 */
BOOL IsCollisionNodeEnabled(CollisionNode *node) {
    return (node->flags & COLLISION_NODE_FLAG_DISABLED) == 0;
}

/**
 * @note Address: 0x800B7810
 * @note Size: 0x32C
 * @note Match: 100.00% (fuzzy)
 *
 * Collects every enabled node at or below the sibling chain `node` whose
 * flags share a bit with `mask` (0 = any) and whose bounds overlap the box.
 * Branches (tree state 2) contribute their matching descendants, leaves
 * themselves (with COLLISION_NODE_FLAG_HIT_MARK cleared). Returns the result
 * list, linked through resultNext.
 */
CollisionNode *QueryCollisionTreeRange(CollisionNode *node, f32 *boxMin, f32 *boxMax, s32 mask) {
    CollisionNode *result = NULL;

    while (node != NULL) {
        if (IsCollisionNodeEnabled(node) && (!mask || (node->flags & mask)) &&
            TestCollisionNodeAabbOverlap(node, boxMin, boxMax)) {
            if (node->treeState == 2) {
                CollisionNode *sub = QueryCollisionTreeRange(node->child, boxMin, boxMax, mask);
                CollisionNode *head;
                CollisionNode *tail;

                /* Permuter-found: the head/tail copies only steer register
                 * allocation (retail keeps the head in its own register and
                 * walks the tail in another); no confirmed basis in source. */
                tail = head = sub;
                if (sub != NULL) {
                    CollisionNode *last = tail;

                    while (last->resultNext != NULL) {
                        last = last->resultNext;
                    }
                    last->resultNext = result;
                    result = head;
                }
            } else {
                node->resultNext = result;
                result = node;
                node->flags &= ~COLLISION_NODE_FLAG_HIT_MARK;
            }
        }
        node = node->next;
    }
    return result;
}
