#include <dolphin/types.h>
#include <string.h>
#include "game/ComputeTriangleNormal.h"
#include "game/GameHeap.h"
#include "game/IndexedElementArray.h"
#include "game/BuildOctree.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/Vec3NormalizeH.h"

extern const f32 kFltMax;
extern const f32 kNegFltMax;
extern const f32 lbl_8029ECB8;
extern const f32 kOneThird;

/* Retail recomputes each repeated subexpression here (the counts' and
 * children's addresses in the split loop): it was built without CSE. */
#pragma opt_common_subs off

/**
 * @note Address: 0x800A8E64
 * @note Size: 0x658
 * @note Match: 97.16% (fuzzy)
 *
 * Builds the collision level of the octree below `node` over `triCount`
 * triangles and `quadCount` quads whose vertices are in `vertices`. A node
 * below a render node with fewer than 16 faces becomes a collision leaf.
 * Otherwise the faces are sorted by the octant their center falls in, each
 * non-empty octant gets a child node from the root's nodePool built
 * recursively, and the node's box shrinks to its children's. Returns FALSE
 * when the pool runs out.
 *
 * NonMatching: register numbering only (the octant sort's cursors and the
 * split loop's pointers).
 */
BOOL BuildOctreeCollisionNode(OctreeRoot *root, OctreeNode *node, s32 triCount, OctreeBuildTri *tris, s32 quadCount,
                              OctreeBuildQuad *quads, OctreeVertex *vertices) {
    OctreeBuildQuad swapQuad;
    u32 triCounts[8];
    u32 quadCounts[8];
    OctreeBuildTri swapTri;
    Vec center;
    Vec min;
    Vec max;
    OctreeBuildTri *tri;
    OctreeBuildTri *search;
    OctreeBuildQuad *quad;
    OctreeBuildQuad *searchQuad;
    OctreeNode *child;
    u32 j;
    s32 octant;
    s32 i;

    MidpointVec(&center, &node->max, &node->min);
    if (node->isRenderLeaf == 0 && triCount + quadCount < 16) {
        BuildOctreeCollisionLeaf(root, node, triCount, tris, quadCount, quads, vertices);
        return TRUE;
    }

    for (i = 7; i >= 0; i--) {
        triCounts[i] = 0;
    }
    for (i = 0, tri = tris; i < triCount; i++, tri++) {
        octant = 0;
        if (tri->center.x >= center.x) {
            octant |= 1;
        }
        if (tri->center.z >= center.z) {
            octant |= 2;
        }
        if (tri->center.y >= center.y) {
            octant |= 4;
        }
        tri->octant = octant;
        triCounts[octant]++;
    }
    for (i = 7; i >= 0; i--) {
        quadCounts[i] = 0;
    }
    for (i = 0, quad = quads; i < quadCount; i++, quad++) {
        octant = 0;
        if (quad->center.x >= center.x) {
            octant |= 1;
        }
        if (quad->center.z >= center.z) {
            octant |= 2;
        }
        if (quad->center.y >= center.y) {
            octant |= 4;
        }
        quad->octant = octant;
        quadCounts[octant]++;
    }

    tri = tris;
    for (octant = 0; octant < 7; octant++) {
        search = tri + triCounts[octant];
        for (j = 0; j < triCounts[octant]; tri++, j++) {
            if (tri->octant != octant) {
                for (; search < tris + triCount; search++) {
                    if (search->octant == octant) {
                        swapTri = *tri;
                        *tri = *search;
                        *search = swapTri;
                        break;
                    }
                }
            }
        }
    }
    quad = quads;
    for (octant = 0; octant < 7; octant++) {
        searchQuad = quad + quadCounts[octant];
        for (j = 0; j < quadCounts[octant]; quad++, j++) {
            if (quad->octant != octant) {
                for (; searchQuad < quads + quadCount; searchQuad++) {
                    if (searchQuad->octant == octant) {
                        swapQuad = *quad;
                        *quad = *searchQuad;
                        *searchQuad = swapQuad;
                        break;
                    }
                }
            }
        }
    }

    min.x = kFltMax;
    min.y = kFltMax;
    min.z = kFltMax;
    max.x = kNegFltMax;
    max.y = kNegFltMax;
    max.z = kNegFltMax;
    tri = tris;
    quad = quads;
    for (i = 0; i < 8; i++) {
        if (triCounts[i] != 0 || quadCounts[i] != 0) {
            child = PushIndexedElement(root->nodePool);
            if (child == NULL) {
                return FALSE;
            }
            memset(child, 0, sizeof(OctreeNode));
            node->children[i] = (OctreeNode *) (GetIndexedElementIndex(root->nodePool, child) + 1);
            child->min.x = LerpF32(node->min.x, node->max.x, g_octantBounds[i].minX);
            child->min.y = LerpF32(node->min.y, node->max.y, g_octantBounds[i].minY);
            child->min.z = LerpF32(node->min.z, node->max.z, g_octantBounds[i].minZ);
            child->max.x = LerpF32(node->min.x, node->max.x, g_octantBounds[i].maxX);
            child->max.y = LerpF32(node->min.y, node->max.y, g_octantBounds[i].maxY);
            child->max.z = LerpF32(node->min.z, node->max.z, g_octantBounds[i].maxZ);
            if (!BuildOctreeCollisionNode(root, child, triCounts[i], tri, quadCounts[i], quad, vertices)) {
                return FALSE;
            }
            if (min.x > child->min.x) {
                min.x = child->min.x;
            }
            if (min.y > child->min.y) {
                min.y = child->min.y;
            }
            if (min.z > child->min.z) {
                min.z = child->min.z;
            }
            if (max.x < child->max.x) {
                max.x = child->max.x;
            }
            if (max.y < child->max.y) {
                max.y = child->max.y;
            }
            if (max.z < child->max.z) {
                max.z = child->max.z;
            }
            tri += triCounts[i];
            quad += quadCounts[i];
        }
    }
    node->min = min;
    node->max = max;
    return TRUE;
}

#pragma opt_common_subs reset

/**
 * @note Address: 0x800A94BC
 * @note Size: 0x548
 * @note Match: 99.76% (fuzzy)
 *
 * Makes `node` a collision leaf over the given faces: appends an OctreeFace
 * per face to the root's facePool (vertex indices remapped into the render
 * node's vertex pool, kind copied, plane left for LinkOctreeNode) and fits
 * the node's box to the faces' vertices. The face lists hold facePool
 * indices until LinkOctreeNode resolves them.
 *
 * NonMatching: register numbering only (the quad loop's cursor and counter
 * are swapped).
 */
void BuildOctreeCollisionLeaf(OctreeRoot *root, OctreeNode *node, s32 triCount, OctreeBuildTri *tris, s32 quadCount,
                              OctreeBuildQuad *quads, OctreeVertex *vertices) {
    OctreeFace *face;
    OctreeBuildQuad *quad;
    s32 i;
    OctreeBuildTri *tri;
    u32 *remap = root->vertexRemap;

    node->isLeaf = triCount + quadCount;
    node->min.x = kFltMax;
    node->min.y = kFltMax;
    node->min.z = kFltMax;
    node->max.x = kNegFltMax;
    node->max.y = kNegFltMax;
    node->max.z = kNegFltMax;
    if (triCount > 0) {
        node->tris = (OctreeFace *) root->facePool->count;
        for (tri = tris, i = 0; i < triCount; tri++, i++) {
            face = PushIndexedElement(root->facePool);
            face->vtxIndex[0] = (u8) remap[tri->vtxIndex[0]] - 1;
            face->vtxIndex[1] = (u8) remap[tri->vtxIndex[1]] - 1;
            face->vtxIndex[2] = (u8) remap[tri->vtxIndex[2]] - 1;
            face->vtxIndex[3] = 0xFF;
            face->kind = tri->kind;
            face->quadFallbackFlags = 0;
            GrowBoxToPoint(&node->min, &node->max, &vertices[tri->vtxIndex[0]].pos);
            GrowBoxToPoint(&node->min, &node->max, &vertices[tri->vtxIndex[1]].pos);
            GrowBoxToPoint(&node->min, &node->max, &vertices[tri->vtxIndex[2]].pos);
        }
        node->triCount = triCount;
    }
    if (quadCount > 0) {
        node->quads = (OctreeFace *) root->facePool->count;
        for (quad = quads, i = 0; i < quadCount; quad++, i++) {
            face = PushIndexedElement(root->facePool);
            face->vtxIndex[0] = (u8) remap[quad->vtxIndex[0]] - 1;
            face->vtxIndex[1] = (u8) remap[quad->vtxIndex[1]] - 1;
            face->vtxIndex[2] = (u8) remap[quad->vtxIndex[2]] - 1;
            face->vtxIndex[3] = (u8) remap[quad->vtxIndex[3]] - 1;
            face->kind = quad->kind;
            face->quadFallbackFlags = 0;
            GrowBoxToPoint(&node->min, &node->max, &vertices[quad->vtxIndex[0]].pos);
            GrowBoxToPoint(&node->min, &node->max, &vertices[quad->vtxIndex[1]].pos);
            GrowBoxToPoint(&node->min, &node->max, &vertices[quad->vtxIndex[2]].pos);
            GrowBoxToPoint(&node->min, &node->max, &vertices[quad->vtxIndex[3]].pos);
        }
        node->quadCount = quadCount;
    }
}

/* The plane through `v0` with the face's normal. */
static inline void SetFacePlaneDistance(OctreeFace *face, OctreeVertex *v0) {
    face->plane.d = -DotVec(&face->plane.normal, &v0->pos);
}

/**
 * @note Address: 0x800A9A04
 * @note Size: 0x144
 * @note Match: 100.00% (fuzzy)
 *
 * Builds the octree under `root` from the mesh AddShapeToOctreeMesh
 * gathered, frees that mesh, shrinks the pools to fit and links the nodes.
 * Returns TRUE.
 */
BOOL BuildOctree(OctreeRoot *root) {
    root->vertexRemapCount = root->buildVertices->count;
    root->vertexRemap = GameHeapAlloc(root->vertexRemapCount * 4);
    root->slotTriPool = CreateIndexedElementArray(4, 0x1000, 0x400);
    root->slotQuadPool = CreateIndexedElementArray(4, 0x1000, 0x400);
    root->vertexPool = CreateIndexedElementArray(sizeof(OctreeVertex), 0x1000, 0x400);
    root->facePool = CreateIndexedElementArray(sizeof(OctreeFace), 0x1000, 0x400);
    BuildOctreeNode(root, &root->node, root->buildTris->count, GetIndexedElementData(root->buildTris),
                    root->buildQuads->count, GetIndexedElementData(root->buildQuads));
    GameHeapFree(root->vertexRemap);
    if (root->buildVertices != NULL) {
        FreeIndexedElementArray(root->buildVertices);
        root->buildVertices = NULL;
    }
    if (root->buildTris != NULL) {
        FreeIndexedElementArray(root->buildTris);
        root->buildTris = NULL;
    }
    if (root->buildQuads != NULL) {
        FreeIndexedElementArray(root->buildQuads);
        root->buildQuads = NULL;
    }
    ShrinkIndexedElementArray(root->nodePool);
    ShrinkIndexedElementArray(root->slotTriPool);
    ShrinkIndexedElementArray(root->slotQuadPool);
    ShrinkIndexedElementArray(root->vertexPool);
    ShrinkIndexedElementArray(root->facePool);
    LinkOctreeNode(root, &root->node, NULL);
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
 * gets quadFallbackFlags bit 0. A render node resolves its vertex pool and
 * per-slot face lists, then hands the pool to its children. Child indices
 * are 1-based, 0 meaning none.
 */
void LinkOctreeNode(OctreeRoot *root, OctreeNode *node, OctreeVertex *vertices) {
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

/**
 * @note Address: 0x800A9E1C
 * @note Size: 0x614
 * @note Match: 96.34% (fuzzy)
 *
 * Adds the mesh of `node`'s shape to the one `root` gathers for
 * BuildOctree, creating the build pools on first use. Each primitive's
 * texture gets a draw slot (a new one the first time it is seen), its
 * vertices are decoded into buildVertices (growing the root's box), and
 * its triangles and quads are appended with their slot, kind and center.
 * Returns TRUE.
 *
 * NonMatching: register numbering, and retail loads the vertex count into
 * r4 and copies it to firstVertex where this build loads it directly.
 */
BOOL AddShapeToOctreeMesh(OctreeRoot *root, CollisionNode *node) {
    ShapeRecord *shape = root->shapeTable->entries[node->shapeIndex].shape;
    ShapePrimitive *prim;
    OctreeVertexDecoder decode;
    OctreeVertex *vertex;
    OctreeVertex *v0;
    OctreeVertex *v1;
    OctreeVertex *v2;
    OctreeVertex *v3;
    OctreeBuildTri *tri;
    OctreeBuildQuad *quad;
    u16 *faces;
    u16 triCount;
    u16 quadCount;
    u32 firstVertex;
    s32 slot;
    s32 i;
    s32 j;

    if (root->nodePool == NULL) {
        root->nodePool = CreateIndexedElementArray(sizeof(OctreeNode), 0x1000, 0x100);
    }
    if (root->buildVertices == NULL) {
        root->buildVertices = CreateIndexedElementArray(sizeof(OctreeVertex), 0x1000, 0x400);
    }
    if (root->buildTris == NULL) {
        root->buildTris = CreateIndexedElementArray(sizeof(OctreeBuildTri), 0x1000, 0x400);
    }
    if (root->buildQuads == NULL) {
        root->buildQuads = CreateIndexedElementArray(sizeof(OctreeBuildQuad), 0x1000, 0x400);
    }

    for (i = 0, prim = &shape->firstPrimitive; i < shape->primitiveCount; i++, prim = NextShapePrimitive(prim)) {
        void *src = prim->vertices;

        slot = -1;
        for (j = 0; j < root->slotCount; j++) {
            if (root->slotTextureIds[j] == prim->textureId) {
                slot = j;
                break;
            }
        }
        if (slot < 0) {
            slot = root->slotCount++;
            root->slotTextureIds[slot] = prim->textureId;
        }

        firstVertex = root->buildVertices->count;
        GrowIndexedElementArray(root->buildVertices, firstVertex + prim->vertexCount);
        decode = g_octreeVertexDecoders[prim->uvSetCount + ((prim->flags & SHAPE_PRIMITIVE_HAS_COLOR) ? 4 : 0)];
        vertex = GetIndexedElement(root->buildVertices, firstVertex);
        for (j = 0; j < prim->vertexCount; vertex++, j++) {
            src = decode(vertex, src);
            GrowBoxToPoint(&root->node.min, &root->node.max, &vertex->pos);
        }

        faces = src;
        triCount = faces[0];
        quadCount = faces[1];
        faces += 2;
        if (prim->flags & SHAPE_PRIMITIVE_FACE_KINDS) {
            for (j = 0; j < triCount; faces += 4, j++) {
                u16 kind = faces[3];
                u16 i2 = faces[2];
                u16 i1 = faces[1];
                u16 i0 = faces[0];

                tri = PushIndexedElement(root->buildTris);
                tri->slot = slot;
                tri->vtxIndex[0] = i0 + firstVertex;
                tri->vtxIndex[1] = i1 + firstVertex;
                tri->vtxIndex[2] = i2 + firstVertex;
                tri->kind = kind;
                v0 = GetIndexedElement(root->buildVertices, tri->vtxIndex[0]);
                v1 = GetIndexedElement(root->buildVertices, tri->vtxIndex[1]);
                v2 = GetIndexedElement(root->buildVertices, tri->vtxIndex[2]);
                AddVec(&tri->center, &v0->pos, &v1->pos);
                AddVecInPlace(&tri->center, &v2->pos);
                ScaleVec(&tri->center, &tri->center, kOneThird);
            }
            for (j = 0; j < quadCount; faces += 5, j++) {
                u16 kind = faces[4];
                u16 i3 = faces[3];
                u16 i2 = faces[2];
                u16 i1 = faces[1];
                u16 i0 = faces[0];

                quad = PushIndexedElement(root->buildQuads);
                quad->slot = slot;
                quad->vtxIndex[0] = i0 + firstVertex;
                quad->vtxIndex[1] = i1 + firstVertex;
                quad->vtxIndex[2] = i2 + firstVertex;
                quad->vtxIndex[3] = i3 + firstVertex;
                quad->kind = kind;
                v0 = GetIndexedElement(root->buildVertices, quad->vtxIndex[0]);
                v1 = GetIndexedElement(root->buildVertices, quad->vtxIndex[1]);
                v2 = GetIndexedElement(root->buildVertices, quad->vtxIndex[2]);
                v3 = GetIndexedElement(root->buildVertices, quad->vtxIndex[3]);
                AverageVec4(&quad->center, &v0->pos, &v1->pos, &v2->pos, &v3->pos);
            }
        } else {
            for (j = 0; j < triCount; j++, faces += 3) {
                u16 i2 = faces[2];
                u16 i1 = faces[1];
                u16 i0 = faces[0];

                tri = PushIndexedElement(root->buildTris);
                tri->slot = slot;
                tri->vtxIndex[0] = i0 + firstVertex;
                tri->vtxIndex[1] = i1 + firstVertex;
                tri->vtxIndex[2] = i2 + firstVertex;
                tri->kind = 0;
                v0 = GetIndexedElement(root->buildVertices, tri->vtxIndex[0]);
                v1 = GetIndexedElement(root->buildVertices, tri->vtxIndex[1]);
                v2 = GetIndexedElement(root->buildVertices, tri->vtxIndex[2]);
                AddVec(&tri->center, &v0->pos, &v1->pos);
                AddVecInPlace(&tri->center, &v2->pos);
                ScaleVec(&tri->center, &tri->center, kOneThird);
            }
            for (j = 0; j < quadCount; faces += 4, j++) {
                u16 i3 = faces[3];
                u16 i2 = faces[2];
                u16 i1 = faces[1];
                u16 i0 = faces[0];

                quad = PushIndexedElement(root->buildQuads);
                quad->slot = slot;
                quad->vtxIndex[0] = i0 + firstVertex;
                quad->vtxIndex[1] = i1 + firstVertex;
                quad->vtxIndex[2] = i2 + firstVertex;
                quad->vtxIndex[3] = i3 + firstVertex;
                quad->kind = 0;
                v0 = GetIndexedElement(root->buildVertices, quad->vtxIndex[0]);
                v1 = GetIndexedElement(root->buildVertices, quad->vtxIndex[1]);
                v2 = GetIndexedElement(root->buildVertices, quad->vtxIndex[2]);
                v3 = GetIndexedElement(root->buildVertices, quad->vtxIndex[3]);
                AverageVec4(&quad->center, &v0->pos, &v1->pos, &v2->pos, &v3->pos);
            }
        }
    }
    return TRUE;
}
