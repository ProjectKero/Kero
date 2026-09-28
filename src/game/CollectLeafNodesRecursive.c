#include <dolphin/types.h>
#include "game/CollectLeafNodesRecursive.h"

/**
 * @note Address: 0x800A6F08
 * @note Size: 0x7F4
 * @note Match: 100.00% (fuzzy)
 *
 * Links every leaf at or below `node` onto `*listHead` and returns the OR of
 * their masks. A leaf `node` returns its full mask; below that only the low
 * word is accumulated. MWCC inlines the recursion one level, so retail's body
 * checks all 64 grandchildren directly.
 */
u64 CollectLeafNodesRecursive(OctreeNode *node, OctreeNode **listHead) {
    u32 mask;

    if (node->isRenderLeaf != 0) {
        node->next = *listHead;
        *listHead = node;
        return node->slotMask;
    }
    mask = 0;
    if (node->children[0] != NULL) {
        mask |= (u32) CollectLeafNodesRecursive(node->children[0], listHead);
    }
    if (node->children[1] != NULL) {
        mask |= (u32) CollectLeafNodesRecursive(node->children[1], listHead);
    }
    if (node->children[2] != NULL) {
        mask |= (u32) CollectLeafNodesRecursive(node->children[2], listHead);
    }
    if (node->children[3] != NULL) {
        mask |= (u32) CollectLeafNodesRecursive(node->children[3], listHead);
    }
    if (node->children[4] != NULL) {
        mask |= (u32) CollectLeafNodesRecursive(node->children[4], listHead);
    }
    if (node->children[5] != NULL) {
        mask |= (u32) CollectLeafNodesRecursive(node->children[5], listHead);
    }
    if (node->children[6] != NULL) {
        mask |= (u32) CollectLeafNodesRecursive(node->children[6], listHead);
    }
    if (node->children[7] != NULL) {
        mask |= (u32) CollectLeafNodesRecursive(node->children[7], listHead);
    }
    return mask;
}
