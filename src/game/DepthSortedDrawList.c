#include <dolphin/types.h>
#include "game/DepthSortedDrawList.h"

/**
 * @note Address: 0x8012DFA8
 * @note Size: 0x70
 *
 * AddDepthSortedDraw with the depth passed first. No caller found.
 */
void AddDepthSortedDrawDepthFirst(DepthSortedDrawList *list, f32 depth, void *owner, void *item, s32 drawHandle) {
    DepthSortedDraw *draw = &list->entries[list->count++];

    draw->depth = depth;
    draw->owner = owner;
    draw->item = item;
    draw->drawHandle = drawHandle;
    draw->farther = NULL;
    draw->nearer = NULL;
    if (list->root == NULL) {
        list->root = draw;
    } else {
        InsertDepthSortedDraw(list->root, draw);
    }
}

/**
 * @note Address: 0x8012E018
 * @note Size: 0x70
 *
 * Appends a draw to `list`'s entry array and links it into the depth tree.
 */
void AddDepthSortedDraw(DepthSortedDrawList *list, void *owner, void *item, s32 drawHandle, f32 depth) {
    DepthSortedDraw *draw = &list->entries[list->count++];

    draw->depth = depth;
    draw->owner = owner;
    draw->item = item;
    draw->drawHandle = drawHandle;
    draw->farther = NULL;
    draw->nearer = NULL;
    if (list->root == NULL) {
        list->root = draw;
    } else {
        InsertDepthSortedDraw(list->root, draw);
    }
}

/**
 * @note Address: 0x8012E088
 * @note Size: 0x70
 *
 * AddDepthSortedDrawDepthFirst with no draw handle. No caller found.
 */
void AddDepthSortedDrawNoHandle(DepthSortedDrawList *list, f32 depth, void *owner, void *item) {
    DepthSortedDraw *draw = &list->entries[list->count++];

    draw->depth = depth;
    draw->owner = owner;
    draw->item = item;
    draw->drawHandle = 0;
    draw->farther = NULL;
    draw->nearer = NULL;
    if (list->root == NULL) {
        list->root = draw;
    } else {
        InsertDepthSortedDraw(list->root, draw);
    }
}

/**
 * @note Address: 0x8012E0F8
 * @note Size: 0x3E4
 *
 * MWCC inlines the recursion three levels deep.
 */
void InsertDepthSortedDraw(DepthSortedDraw *root, DepthSortedDraw *draw) {
    if (draw->depth <= root->depth) {
        if (root->nearer == NULL) {
            root->nearer = draw;
        } else {
            InsertDepthSortedDraw(root->nearer, draw);
        }
    } else {
        if (root->farther == NULL) {
            root->farther = draw;
        } else {
            InsertDepthSortedDraw(root->farther, draw);
        }
    }
}
