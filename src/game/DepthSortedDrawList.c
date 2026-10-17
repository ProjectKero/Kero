#include <dolphin/types.h>
#include <stddef.h>

#include "game/DepthSortedDrawList.h"

/**
 * @note Address: 0x8012E0F8
 * @note Size: 0x3E4
 * @note Match: 100%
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

/**
 * @note Address: 0x8012E088
 * @note Size: 0x70
 * @note Match: 100%
 *
 * AddDepthSortedDrawDepthFirst with no vertex buffer.
 */
void AddDepthSortedDrawNoVertices(DepthSortedDrawList *list, f32 depth, void *owner, void *item) {
    DepthSortedDraw *draw = &list->entries[list->count++];

    draw->depth = depth;
    draw->owner = owner;
    draw->item = item;
    draw->vertices = NULL;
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
 * @note Match: 100%
 *
 * Appends a draw to `list`'s entry array and links it into the depth tree.
 */
void AddDepthSortedDraw(DepthSortedDrawList *list, void *owner, void *item, void *vertices, f32 depth) {
    DepthSortedDraw *draw = &list->entries[list->count++];

    draw->depth = depth;
    draw->owner = owner;
    draw->item = item;
    draw->vertices = vertices;
    draw->farther = NULL;
    draw->nearer = NULL;
    if (list->root == NULL) {
        list->root = draw;
    } else {
        InsertDepthSortedDraw(list->root, draw);
    }
}

/**
 * @note Address: 0x8012DFA8
 * @note Size: 0x70
 * @note Match: 100%
 *
 * AddDepthSortedDraw with the depth passed first.
 */
void AddDepthSortedDrawDepthFirst(DepthSortedDrawList *list, f32 depth, void *owner, void *item, void *vertices) {
    DepthSortedDraw *draw = &list->entries[list->count++];

    draw->depth = depth;
    draw->owner = owner;
    draw->item = item;
    draw->vertices = vertices;
    draw->farther = NULL;
    draw->nearer = NULL;
    if (list->root == NULL) {
        list->root = draw;
    } else {
        InsertDepthSortedDraw(list->root, draw);
    }
}
