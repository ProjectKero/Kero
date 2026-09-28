#include <dolphin/types.h>
#include <string.h>
#include "game/FreeOctreeRoot.h"
#include "game/IndexedElementArray.h"
#include "game/GameHeap.h"

extern const f32 kFltMax;
extern const f32 kNegFltMax;

/**
 * @note Address: 0x800AA6A8
 * @note Size: 0x124
 * @note Match: 99.45% (fuzzy)
 *
 * Frees a mesh octree root (a type 7 scene node's extra data) with every
 * pool it owns, including the decals' vertex arrays. The root is cleared
 * back to AllocOctreeRoot's empty state before it is freed.
 *
 * NonMatching: register numbering only (the decal loop's counter and
 * cursor are swapped).
 */
void FreeOctreeRoot(OctreeRoot *root) {
    s32 i;

    if (root != NULL) {
        if (root->nodePool != NULL) {
            FreeIndexedElementArray(root->nodePool);
        }
        if (root->buildVertices != NULL) {
            FreeIndexedElementArray(root->buildVertices);
        }
        if (root->buildTris != NULL) {
            FreeIndexedElementArray(root->buildTris);
        }
        if (root->buildQuads != NULL) {
            FreeIndexedElementArray(root->buildQuads);
        }
        if (root->slotTriPool != NULL) {
            FreeIndexedElementArray(root->slotTriPool);
        }
        if (root->slotQuadPool != NULL) {
            FreeIndexedElementArray(root->slotQuadPool);
        }
        if (root->vertexPool != NULL) {
            FreeIndexedElementArray(root->vertexPool);
        }
        if (root->facePool != NULL) {
            FreeIndexedElementArray(root->facePool);
        }

        for (i = 0; i < root->decalCount; i++) {
            if (root->decals[i].vertices != NULL) {
                FreeIndexedElementArray(root->decals[i].vertices);
            }
        }

        memset(root, 0, sizeof(OctreeRoot));
        {
            f32 negMax = kNegFltMax;
            f32 max = kFltMax;

            root->node.min.x = max;
            root->node.min.y = max;
            root->node.min.z = max;
            root->node.max.x = negMax;
            root->node.max.y = negMax;
            root->node.max.z = negMax;
        }
        GameHeapFree(root);
    }
}
