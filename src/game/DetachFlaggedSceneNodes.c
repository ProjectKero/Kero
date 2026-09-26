#include <dolphin/types.h>
#include "game/Scene.h"
#include "game/PoolNodeList.h"
#include "game/DetachFlaggedSceneNodes.h"

/**
 * @note Address: 0x800AD1C4
 * @note Size: 0x294
 *
 * Walks the sibling chain `node` and the enabled branches below it, moving
 * each type-3 node flagged 0x800 onto the scene's field0x14 list and each
 * flagged 0x8 onto its field0x18 list. MWCC inlines the recursion three
 * levels deep.
 */
void DetachFlaggedSceneNodes(Scene *scene, CollisionNode *node) {
    do {
        switch (node->treeState) {
        case 2:
            if (!(node->flags & 0x20000000) && node->child != NULL) {
                DetachFlaggedSceneNodes(scene, node->child);
            }
            break;
        case 3:
            if (node->flags & 0x800) {
                CollisionNode *next = node->next;

                UnlinkPoolNode(node);
                node->next = scene->field0x14;
                scene->field0x14 = node;
                node = next;
                continue;
            }
            if (node->flags & 8) {
                CollisionNode *next = node->next;

                UnlinkPoolNode(node);
                node->next = scene->field0x18;
                scene->field0x18 = node;
                node = next;
                continue;
            }
            break;
        }
        node = node->next;
    } while (node != NULL);
}
