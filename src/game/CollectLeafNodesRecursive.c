#include <dolphin/types.h>
#include <stddef.h>

#include "game/CollectLeafNodesRecursive.h"
#include "game/CourseMeshNode.h"

/**
 * @note Address: 0x800A6F08
 * @note Size: 0x7F4
 *
 * Links every leaf at or below `node` onto `*listHead` and returns the OR of
 * their masks. A leaf `node` returns its full mask; below that only the low
 * word is accumulated.
 */
u64 CollectLeafNodesRecursive(CourseMeshNode *node, CourseMeshNode **listHead) {
    u32 mask;

    if (node->isRenderLeaf != 0) {
        node->next = *listHead;
        *listHead = node;
        return node->slotMask;
    }
    mask = 0;
    if (node->children[0].node != NULL) {
        mask |= CollectLeafNodesRecursive(node->children[0].node, listHead);
    }
    if (node->children[1].node != NULL) {
        mask |= CollectLeafNodesRecursive(node->children[1].node, listHead);
    }
    if (node->children[2].node != NULL) {
        mask |= CollectLeafNodesRecursive(node->children[2].node, listHead);
    }
    if (node->children[3].node != NULL) {
        mask |= CollectLeafNodesRecursive(node->children[3].node, listHead);
    }
    if (node->children[4].node != NULL) {
        mask |= CollectLeafNodesRecursive(node->children[4].node, listHead);
    }
    if (node->children[5].node != NULL) {
        mask |= CollectLeafNodesRecursive(node->children[5].node, listHead);
    }
    if (node->children[6].node != NULL) {
        mask |= CollectLeafNodesRecursive(node->children[6].node, listHead);
    }
    if (node->children[7].node != NULL) {
        mask |= CollectLeafNodesRecursive(node->children[7].node, listHead);
    }
    return mask;
}
