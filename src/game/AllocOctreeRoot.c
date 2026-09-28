#include <dolphin/types.h>
#include <string.h>
#include "game/AllocOctreeRoot.h"
#include "game/GameHeap.h"

extern const f32 kFltMax;
extern const f32 kNegFltMax;

/* Sets all of `v`'s components to `value`. */
static inline void SplatVec(Vec *v, f32 value) {
    v->x = value;
    v->y = value;
    v->z = value;
}

/**
 * @note Address: 0x800AA7CC
 * @note Size: 0x64
 * @note Match: 100.00% (fuzzy)
 *
 * Allocates an empty mesh octree root: zeroed, with an inside-out box
 * (min at FLT_MAX, max at -FLT_MAX) for the mesh to grow it. Returns NULL
 * when the heap is out of memory.
 */
OctreeRoot *AllocOctreeRoot(void) {
    OctreeRoot *root = GameHeapAlloc(sizeof(OctreeRoot));

    if (root != NULL) {
        memset(root, 0, sizeof(OctreeRoot));
        SplatVec(&root->node.min, kFltMax);
        SplatVec(&root->node.max, kNegFltMax);
    }
    return root;
}
