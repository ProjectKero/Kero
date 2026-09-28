#include <dolphin/types.h>
#include "game/ComputeTriangleNormal.h"
#include "game/GameHeap.h"
#include "game/IndexedElementArray.h"
#include "game/BuildOctree.h"
#include "game/PsVec.h"
#include "game/Vec3NormalizeH.h"

extern const f32 lbl_8029ECB8;

/* The plane through `v0` with the face's normal. */
static inline void SetFacePlaneDistance(OctreeFace *face, OctreeVertex *v0) {
    face->plane.d = -DotVec(&face->plane.normal, &v0->pos);
}

/**
 * @note Address: 0x800A9A04
 * @note Size: 0x144
 * @note Match: 100.00% (fuzzy)
 *
 * Builds the octree under `root` from the mesh fn_800A9E1C gathered, frees
 * that mesh, shrinks the pools to fit and links the nodes. Returns TRUE.
 */
BOOL BuildOctree(OctreeNode *root) {
    root->vertexRemapCount = root->buildVertices->count;
    root->vertexRemap = GameHeapAlloc(root->vertexRemapCount * 4);
    root->slotTriPool = CreateIndexedElementArray(4, 0x1000, 0x400);
    root->slotQuadPool = CreateIndexedElementArray(4, 0x1000, 0x400);
    root->vertexPool = CreateIndexedElementArray(sizeof(OctreeVertex), 0x1000, 0x400);
    root->facePool = CreateIndexedElementArray(sizeof(OctreeFace), 0x1000, 0x400);
    fn_800A7CF8(root, root, root->buildFaces->count, GetIndexedElementData(root->buildFaces), root->build388->count,
                GetIndexedElementData(root->build388));
    GameHeapFree(root->vertexRemap);
    if (root->buildVertices != NULL) {
        FreeIndexedElementArray(root->buildVertices);
        root->buildVertices = NULL;
    }
    if (root->buildFaces != NULL) {
        FreeIndexedElementArray(root->buildFaces);
        root->buildFaces = NULL;
    }
    if (root->build388 != NULL) {
        FreeIndexedElementArray(root->build388);
        root->build388 = NULL;
    }
    ShrinkIndexedElementArray(root->nodePool);
    ShrinkIndexedElementArray(root->slotTriPool);
    ShrinkIndexedElementArray(root->slotQuadPool);
    ShrinkIndexedElementArray(root->vertexPool);
    ShrinkIndexedElementArray(root->facePool);
    LinkOctreeNode(root, root, NULL);
    return TRUE;
}

/**
 * @note Address: 0x800A9B48
 * @note Size: 0x2D4
 * @note Match: 100.00% (fuzzy)
 *
 * Turns a loaded octree node's element indices into pointers into
 * `root`'s pools, recursively. A leaf takes `vertices` as its vertex pool
 * and gets its face planes computed; a quad's normal is the average of its
 * two triangles', and a quad whose average is too short (a folded quad)
 * gets quadFallbackFlags bit 0. A render leaf resolves its vertex pool and
 * per-slot face lists, then hands the pool to its children. Child indices are 1-based, 0 meaning none.
 */
void LinkOctreeNode(OctreeNode *root, OctreeNode *node, OctreeVertex *vertices) {
    s32 i;
    OctreeFace *face;

    if (node->isLeaf) {
        node->vertices = vertices;
        if (node->triCount != 0) {
            node->tris = GetIndexedElement(root->facePool, (u32) node->tris);
            for (i = 0, face = node->tris; i < node->triCount; i++, face++) {
                OctreeVertex *v0;

                ComputeTriangleNormal(&face->plane.normal, v0 = &vertices[face->vtxIndex[0]],
                                      &vertices[face->vtxIndex[1]], &vertices[face->vtxIndex[2]]);
                SetFacePlaneDistance(face, v0);
            }
        }
        if (node->quadCount != 0) {
            f32 minLength;

            node->quads = GetIndexedElement(root->facePool, (u32) node->quads);
            minLength = lbl_8029ECB8;
            for (i = 0, face = node->quads; i < node->quadCount; i++, face++) {
                OctreeVertex *v0 = &vertices[face->vtxIndex[0]];
                OctreeVertex *v1 = &vertices[face->vtxIndex[1]];
                OctreeVertex *v2 = &vertices[face->vtxIndex[2]];
                OctreeVertex *v3 = &vertices[face->vtxIndex[3]];
                Vec normal0;
                Vec normal1;

                ComputeTriangleNormal(&normal0, v3, v0, v1);
                ComputeTriangleNormal(&normal1, v1, v2, v3);
                MidpointVec(&face->plane.normal, &normal0, &normal1);
                if (NormalizeVec3(&face->plane.normal) < minLength) {
                    face->quadFallbackFlags = 1;
                }
                SetFacePlaneDistance(face, v1);
            }
        }
        return;
    }

    if (node->isRenderLeaf) {
        node->vertices = GetIndexedElement(root->vertexPool, (u32) node->vertices);
        for (i = 0; i < 64; i++) {
            if (node->slotTriCount[i] != 0) {
                node->slotTris[i] = GetIndexedElement(root->slotTriPool, (u32) node->slotTris[i]);
                if (node->tris == NULL) {
                    node->tris = node->slotTris[i];
                }
            } else {
                node->slotTris[i] = NULL;
            }
            if (node->slotQuadCount[i] != 0) {
                node->slotQuads[i] = GetIndexedElement(root->slotQuadPool, (u32) node->slotQuads[i]);
                if (node->quads == NULL) {
                    node->quads = node->slotQuads[i];
                }
            } else {
                node->slotQuads[i] = NULL;
            }
        }
        vertices = node->vertices;
    }
    for (i = 0; i < 8; i++) {
        if ((s32) node->children[i] > 0) {
            node->children[i] = GetIndexedElement(root->nodePool, (s32) node->children[i] - 1);
            LinkOctreeNode(root, node->children[i], vertices);
        }
    }
}
