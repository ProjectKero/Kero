#include <dolphin/types.h>
#include "game/CollisionNode.h"
#include "game/MergeAabbTreeRecursive.h"
#include "game/Scene.h"
#include "game/SceneFltMax.h"

/**
 * @note Address: 0x800B2058
 * @note Size: 0x15C
 *
 * Recomputes the bounds of every node in the actor pool `pool` (the node
 * count at +8, the 0x80-byte nodes from +0x10, the shape table at +0).
 * A shape node (treeState 3) takes its shape's box; one flagged 0x10 with
 * shape kind 0 also becomes treeState 11 and drops flags 0x800100. A
 * branch (treeState 2) starts empty, then every root branch with a child
 * is merged up from its subtree (MergeAabbTreeRecursive).
 *
 * NonMatching: register numbering only (the node pointer and its flags
 * swap r5/r7).
 */
void fn_800B2058(void *pool) {
    u8 *base = pool;
    CollisionNode *node;
    s32 i;

    node = (CollisionNode *) (base + 0x10);
    for (i = 0; i < *(s32 *) (base + 8); i++) {
        switch (node->treeState) {
        case 3: {
            u32 flags = node->flags;
            ShapeRecord *shape = (*(ShapeTable **) base)->entries[node->shapeIndex].shape;

            if (flags & 0x10) {
                switch (flags & 3) {
                case 0:
                    node->treeState = 0xB;
                    node->flags &= ~0x800100;
                    break;
                }
            }
            node->extentMin.x = shape->min.x;
            node->extentMin.y = shape->min.y;
            node->extentMin.z = shape->min.z;
            node->extentMax.x = shape->max.x;
            node->extentMax.y = shape->max.y;
            node->extentMax.z = shape->max.z;
            break;
        }
        case 2: {
            f32 emptyMin = kSceneFltMax;
            f32 emptyMax = kSceneNegFltMax;

            node->extentMin.x = emptyMin;
            node->extentMin.y = emptyMin;
            node->extentMin.z = emptyMin;
            node->extentMax.x = emptyMax;
            node->extentMax.y = emptyMax;
            node->extentMax.z = emptyMax;
            break;
        }
        }
        node = (CollisionNode *) ((u8 *) node + 0x80);
    }

    node = (CollisionNode *) (base + 0x10);
    for (i = 0; i < *(s32 *) (base + 8); i++) {
        if (node->treeState == 2 && node->parent == NULL && node->child != NULL) {
            MergeAabbTreeRecursive(node, node->child);
        }
        node = (CollisionNode *) ((u8 *) node + 0x80);
    }
}
