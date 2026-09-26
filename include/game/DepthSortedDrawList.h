#ifndef _GAME_DEPTHSORTEDDRAWLIST
#define _GAME_DEPTHSORTEDDRAWLIST

#include <dolphin/types.h>

/* Draws queued with a depth, kept in a binary tree (nearer-or-equal depths
 * to the left) built in place over the list's entry array. */
typedef struct DepthSortedDraw {
    struct DepthSortedDraw *nearer;  /* 0x00: depth <= this one */
    struct DepthSortedDraw *farther; /* 0x04 */
    f32 depth;
    void *owner;
    void *item;
    s32 drawHandle;
} DepthSortedDraw;

typedef struct DepthSortedDrawList {
    DepthSortedDraw *root;
    s32 count;
    DepthSortedDraw entries[1];
} DepthSortedDrawList;

void AddDepthSortedDrawDepthFirst(DepthSortedDrawList *list, f32 depth, void *owner, void *item, s32 drawHandle);
void AddDepthSortedDraw(DepthSortedDrawList *list, void *owner, void *item, s32 drawHandle, f32 depth);
void AddDepthSortedDrawNoHandle(DepthSortedDrawList *list, f32 depth, void *owner, void *item);
void InsertDepthSortedDraw(DepthSortedDraw *root, DepthSortedDraw *draw);

#endif
