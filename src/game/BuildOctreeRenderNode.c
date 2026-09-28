#include <dolphin/types.h>
#include <string.h>
#include "game/BuildOctree.h"
#include "game/IndexedElementArray.h"

extern const f32 kFltMax;
extern const f32 kNegFltMax;

/**
 * @note Address: 0x800A8390
 * @note Size: 0xAD4
 * @note Match: 97.71% (fuzzy)
 *
 * Tries to make `node` a render node over the given faces: its vertex pool
 * is the build vertices they use (in the root's vertexPool, remapped to
 * 1-based indices through vertexRemap), its box fits those vertices, and
 * each draw slot the faces use gets a face list (in slotTriPool and
 * slotQuadPool) of pool-local vertex indices. The collision level below it
 * is then built by BuildOctreeCollisionNode. Returns FALSE, leaving `node`
 * for its caller to split, when more than 255 vertices are used.
 *
 * NonMatching: register numbering, and retail starts the vertex copy's
 * pointers from a zeroed index register and zeroes the counters by copying
 * one zero register where this build loads immediates.
 */
BOOL BuildOctreeRenderNode(OctreeRoot *root, OctreeNode *node, s32 triCount, OctreeBuildTri *tris, s32 quadCount,
                                OctreeBuildQuad *quads) {
    OctreeBuildTri *tri = tris;
    OctreeBuildQuad *quad = quads;
    OctreeVertex *vertices;
    u32 *remap = root->vertexRemap;
    u64 slotMask;
    s32 vertexCount;
    s32 slot;
    s32 faceCount;
    s32 i;

    memset(remap, 0, root->vertexRemapCount * 4);
    slotMask = 0;
    for (i = 0; i < triCount; i++) {
        remap[tri->vtxIndex[0]]++;
        remap[tri->vtxIndex[1]]++;
        remap[tri->vtxIndex[2]]++;
        slotMask |= (u64) 1 << tri->slot;
        tri++;
    }
    for (i = 0; i < quadCount; i++) {
        remap[quad->vtxIndex[0]]++;
        remap[quad->vtxIndex[1]]++;
        remap[quad->vtxIndex[2]]++;
        remap[quad->vtxIndex[3]]++;
        slotMask |= (u64) 1 << quad->slot;
        quad++;
    }

    vertexCount = 0;
    for (i = 0; i < root->vertexRemapCount; remap++, i++) {
        if (*remap != 0) {
            *remap = ++vertexCount;
        }
    }
    node->slotMask = slotMask;
    if (vertexCount > 0xFF) {
        return FALSE;
    }

    node->min.x = kFltMax;
    node->min.y = kFltMax;
    node->min.z = kFltMax;
    node->max.x = kNegFltMax;
    node->max.y = kNegFltMax;
    node->max.z = kNegFltMax;
    node->vertices = (OctreeVertex *) root->vertexPool->count;
    vertices = GetIndexedElementData(root->buildVertices);
    for (i = 0; i < root->vertexRemapCount; i++) {
        if (root->vertexRemap[i] != 0) {
            OctreeVertex *dst = PushIndexedElement(root->vertexPool);

            *dst = vertices[i];
            GrowBoxToPoint(&node->min, &node->max, &dst->pos);
        }
    }

    for (slot = 0; slot < 64; slot++) {
        if (node->slotMask & ((u64) 1 << slot)) {
            node->slotTris[slot] = (OctreeFace *) root->slotTriPool->count;
            for (i = 0, faceCount = 0, tri = tris; i < triCount; tri++, i++) {
                if (slot == tri->slot) {
                    u8 *face = PushIndexedElement(root->slotTriPool);

                    faceCount++;
                    face[0] = (u8) root->vertexRemap[tri->vtxIndex[0]] - 1;
                    face[1] = (u8) root->vertexRemap[tri->vtxIndex[1]] - 1;
                    face[2] = (u8) root->vertexRemap[tri->vtxIndex[2]] - 1;
                }
            }
            node->slotTriCount[slot] = faceCount;

            node->slotQuads[slot] = (OctreeFace *) root->slotQuadPool->count;
            for (i = 0, faceCount = 0, quad = quads; i < quadCount; quad++, i++) {
                if (slot == quad->slot) {
                    u8 *face = PushIndexedElement(root->slotQuadPool);

                    faceCount++;
                    face[0] = (u8) root->vertexRemap[quad->vtxIndex[0]] - 1;
                    face[1] = (u8) root->vertexRemap[quad->vtxIndex[1]] - 1;
                    face[2] = (u8) root->vertexRemap[quad->vtxIndex[2]] - 1;
                    face[3] = (u8) root->vertexRemap[quad->vtxIndex[3]] - 1;
                }
            }
            node->slotQuadCount[slot] = faceCount;
        }
    }

    node->isRenderLeaf = vertexCount;
    node->triCount = triCount;
    node->quadCount = quadCount;
    return BuildOctreeCollisionNode(root, node, triCount, tris, quadCount, quads, vertices);
}
