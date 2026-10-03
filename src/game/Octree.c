#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include <string.h>
#include "game/BuildOctree.h"
#include "game/ClassifyAabbCorners.h"
#include "game/CollectLeafNodesRecursive.h"
#include "game/CollectOctreeLeavesInFrustum.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawOctreeDecal.h"
#include "game/DrawOctreeNodeSlot.h"
#include "game/IndexedElementArray.h"
#include "game/Message.h"
#include "game/PlaneOutcode.h"
#include "game/PsVec.h"
#include "game/RenderPipelineState.h"
#include "game/ComputeTriangleNormal.h"
#include "doom/z_zone.h"
#include "game/Scene.h"
#include "game/ShapeRecord.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_800AA430.h"
#include "game/fn_800AA480.h"
#include "game/fn_800AA4D4.h"
#include "game/fn_800AA528.h"
#include "game/fn_800AA57C.h"
#include "game/fn_800AA5C4.h"
#include "game/fn_800AA610.h"
#include "game/fn_800AA65C.h"
#include "game/FreeOctreeRoot.h"
#include "game/AllocOctreeRoot.h"







typedef struct Word2Pair {
    u32 lo, hi;
} Word2Pair;

/* Classifies the 8 box corners against the view's 6 planes: 1 if all are
 * inside, -1 if all are outside one plane, else 0. */
/* The vertex decoders AddShapeToOctreeMesh reads shape primitives with. */
OctreeVertexDecoder g_octreeVertexDecoders[8] = {
    fn_800AA65C, fn_800AA610, fn_800AA5C4, fn_800AA57C, fn_800AA528, fn_800AA4D4, fn_800AA480, fn_800AA430,
};

OctantBounds g_octantBounds[8] = {
    {0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f},
    {0.5f, 0.0f, 0.0f, 1.0f, 0.5f, 0.5f},
    {0.0f, 0.5f, 0.0f, 0.5f, 1.0f, 0.5f},
    {0.5f, 0.5f, 0.0f, 1.0f, 1.0f, 0.5f},
    {0.0f, 0.0f, 0.5f, 0.5f, 0.5f, 1.0f},
    {0.5f, 0.0f, 0.5f, 1.0f, 0.5f, 1.0f},
    {0.0f, 0.5f, 0.5f, 0.5f, 1.0f, 1.0f},
    {0.5f, 0.5f, 0.5f, 1.0f, 1.0f, 1.0f},
};

static inline s32 ClassifyCornersInFrustum(SceneView *view, Vec *corners) {
    s32 anyOutside = 0;
    s32 allOutside = 0x3F;
    s32 i;

    for (i = 0; i < 8; i++) {
        s32 code = ComputePointPlaneOutcode(&corners[i].x, 6, view->planes);

        allOutside &= code;
        anyOutside |= code;
    }
    if (anyOutside == 0) {
        return 1;
    } else if (allOutside != 0) {
        return -1;
    }
    return 0;
}

/**
 * @note Address: 0x800A76FC
 * @note Size: 0x274
 * @note Match: 99.59% (fuzzy)
 *
 * Tests `node`'s box against the view's six planes. Fully inside: collects
 * every leaf below it. Partly inside: a leaf is collected directly, a branch
 * recurses into its children. Outside: nothing. Returns the OR of the
 * collected leaves' masks.
 *
 * NonMatching: register numbering only.
 */
u64 CollectOctreeLeavesInFrustum(SceneView *view, OctreeNode *node, OctreeNode **listHead) {
    Vec corners[8];
    u64 mask;

    corners[0].x = node->min.x;
    corners[0].y = node->max.y;
    corners[0].z = node->max.z;
    corners[1].x = node->max.x;
    corners[1].y = node->max.y;
    corners[1].z = node->max.z;
    corners[2].x = node->max.x;
    corners[2].y = node->max.y;
    corners[2].z = node->min.z;
    corners[3].x = node->min.x;
    corners[3].y = node->max.y;
    corners[3].z = node->min.z;
    corners[4].x = node->min.x;
    corners[4].y = node->min.y;
    corners[4].z = node->max.z;
    corners[5].x = node->max.x;
    corners[5].y = node->min.y;
    corners[5].z = node->max.z;
    corners[6].x = node->max.x;
    corners[6].y = node->min.y;
    corners[6].z = node->min.z;
    corners[7].x = node->min.x;
    corners[7].y = node->min.y;
    corners[7].z = node->min.z;
    switch (ClassifyCornersInFrustum(view, corners)) {
    case 1:
        return CollectLeafNodesRecursive(node, listHead);
    case 0:
        if (OCTREE_IS_RENDER_LEAF(node)) {
            node->next = *listHead;
            *listHead = node;
            return node->slotMask;
        }
        mask = 0;
        if (node->children[0] != NULL) {
            mask |= CollectOctreeLeavesInFrustum(view, node->children[0], listHead);
        }
        if (node->children[1] != NULL) {
            mask |= CollectOctreeLeavesInFrustum(view, node->children[1], listHead);
        }
        if (node->children[2] != NULL) {
            mask |= CollectOctreeLeavesInFrustum(view, node->children[2], listHead);
        }
        if (node->children[3] != NULL) {
            mask |= CollectOctreeLeavesInFrustum(view, node->children[3], listHead);
        }
        if (node->children[4] != NULL) {
            mask |= CollectOctreeLeavesInFrustum(view, node->children[4], listHead);
        }
        if (node->children[5] != NULL) {
            mask |= CollectOctreeLeavesInFrustum(view, node->children[5], listHead);
        }
        if (node->children[6] != NULL) {
            mask |= CollectOctreeLeavesInFrustum(view, node->children[6], listHead);
        }
        if (node->children[7] != NULL) {
            mask |= CollectOctreeLeavesInFrustum(view, node->children[7], listHead);
        }
        return mask;
    default:
        return 0;
    }
}

/**
 * @note Address: 0x800A7970
 * @note Size: 0x388
 * @note Match: 97.50% (fuzzy)
 *
 * Draws the static scene mesh under `root`: collects the render nodes in
 * view, then for each draw slot any of them uses binds the slot's texture,
 * sets up the vertex format (vertex colors when the bound draw list takes
 * them, one texture coordinate set per texgen) and draws every collected
 * node's faces of that slot. Then draws the decals whose node is in view.
 *
 * NonMatching: register numbering only (retail gives the slot mask r30/r31
 * and `root`/`view` r28/r29).
 */
void DrawOctreeMesh(OctreeRoot *root, SceneView *view) {
    u64 slotMask;
    OctreeNode *leaves;
    s32 texGenCount;
    u64 bit;
    s32 slot;
    s32 i;

    if (root->node.slotMask != 0) {
        leaves = NULL;
        slotMask = 0;
        if (root->node.children[0] != NULL) {
            slotMask |= CollectOctreeLeavesInFrustum(view, root->node.children[0], &leaves);
        }
        if (root->node.children[1] != NULL) {
            slotMask |= CollectOctreeLeavesInFrustum(view, root->node.children[1], &leaves);
        }
        if (root->node.children[2] != NULL) {
            slotMask |= CollectOctreeLeavesInFrustum(view, root->node.children[2], &leaves);
        }
        if (root->node.children[3] != NULL) {
            slotMask |= CollectOctreeLeavesInFrustum(view, root->node.children[3], &leaves);
        }
        if (root->node.children[4] != NULL) {
            slotMask |= CollectOctreeLeavesInFrustum(view, root->node.children[4], &leaves);
        }
        if (root->node.children[5] != NULL) {
            slotMask |= CollectOctreeLeavesInFrustum(view, root->node.children[5], &leaves);
        }
        if (root->node.children[6] != NULL) {
            slotMask |= CollectOctreeLeavesInFrustum(view, root->node.children[6], &leaves);
        }
        if (root->node.children[7] != NULL) {
            slotMask |= CollectOctreeLeavesInFrustum(view, root->node.children[7], &leaves);
        }
        if (leaves != NULL) {
            ClearVtxDesc(GX_VTXFMT0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX8, GX_POS_XYZ, GX_F32, 0);
            SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX8, GX_NRM_XYZ, GX_S16, 0);
            texGenCount = -1;
            for (bit = 1, slot = 0; slot < 64 && slotMask != 0; slot++, bit <<= 1) {
                if (slotMask & bit) {
                    BOOL needFlush;
                    s32 hasColor;
                    s32 newTexGenCount;
                    OctreeNode *leaf;

                    BindTextTexture(root->slotTextureIds[slot]);
                    needFlush = TRUE;
                    hasColor = (g_renderState.drawItemList->unk1C >> 11) & 1;
                    if (hasColor) {
                        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_INDEX8, GX_CLR_RGBA, GX_RGBA8, 0);
                    } else {
                        SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_NONE, GX_CLR_RGBA, GX_RGBA8, 0);
                    }
                    newTexGenCount = g_renderState.drawListNumTexGens;
                    if (texGenCount != newTexGenCount) {
                        for (i = 0; i < newTexGenCount; i++) {
                            SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_INDEX8, GX_TEX_ST, GX_S16, 10);
                        }
                        for (; i < texGenCount; i++) {
                            SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_NONE, GX_TEX_ST, GX_S16, 10);
                        }
                        texGenCount = newTexGenCount;
                    }
                    for (leaf = leaves; leaf != NULL; leaf = leaf->next) {
                        if (leaf->slotMask & bit) {
                            if (needFlush) {
                                FlushChannelState();
                                needFlush = FALSE;
                            }
                            DrawOctreeNodeSlot(leaf, slot, texGenCount, hasColor);
                        }
                    }
                    slotMask &= ~bit;
                }
            }
            for (i = 0; i < root->decalCount; i++) {
                if (ClassifyNodeWorldAabbCorners(view, root->decals[i].node, 6, view->planes) != -1) {
                    DrawOctreeDecal(&root->decals[i]);
                }
            }
        }
    }
}

/* Retail recomputes each repeated subexpression here (the counts' and
 * children's addresses in the split loop): it was built without CSE. */
#pragma opt_common_subs off

/**
 * @note Address: 0x800A7CF8
 * @note Size: 0x698
 * @note Match: 97.87% (fuzzy)
 *
 * Builds the render level of the octree below `node` over `triCount`
 * triangles and `quadCount` quads. A node (other than the root) with fewer
 * than 256 faces becomes a render node if BuildOctreeRenderNode can
 * fit its vertices. Otherwise the faces are sorted by the octant their
 * center falls in, each non-empty octant gets a child node from the root's
 * nodePool built recursively, and the node's box shrinks to its children's
 * and its slotMask gathers theirs. Returns FALSE when the pool runs out.
 *
 * NonMatching: register numbering only (the octant sort).
 */
BOOL BuildOctreeNode(OctreeRoot *root, OctreeNode *node, s32 triCount, OctreeBuildTri *tris, s32 quadCount,
                     OctreeBuildQuad *quads) {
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
    node->slotMask = 0;
    if (triCount + quadCount < 0x100) {
        if (&root->node == node) {
            return TRUE;
        }
        if (BuildOctreeRenderNode(root, node, triCount, tris, quadCount, quads)) {
            return TRUE;
        }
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

    min.x = 3.4028235e+38f;
    min.y = 3.4028235e+38f;
    min.z = 3.4028235e+38f;
    max.x = -3.4028235e+38f;
    max.y = -3.4028235e+38f;
    max.z = -3.4028235e+38f;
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
            if (!BuildOctreeNode(root, child, triCounts[i], tri, quadCounts[i], quad)) {
                return FALSE;
            }
            node->slotMask |= child->slotMask;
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

    node->min.x = 3.4028235e+38f;
    node->min.y = 3.4028235e+38f;
    node->min.z = 3.4028235e+38f;
    node->max.x = -3.4028235e+38f;
    node->max.y = -3.4028235e+38f;
    node->max.z = -3.4028235e+38f;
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

    min.x = 3.4028235e+38f;
    min.y = 3.4028235e+38f;
    min.z = 3.4028235e+38f;
    max.x = -3.4028235e+38f;
    max.y = -3.4028235e+38f;
    max.z = -3.4028235e+38f;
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
    node->min.x = 3.4028235e+38f;
    node->min.y = 3.4028235e+38f;
    node->min.z = 3.4028235e+38f;
    node->max.x = -3.4028235e+38f;
    node->max.y = -3.4028235e+38f;
    node->max.z = -3.4028235e+38f;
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
    root->vertexRemap = Z_Malloc(root->vertexRemapCount * 4);
    root->slotTriPool = CreateIndexedElementArray(4, 0x1000, 0x400);
    root->slotQuadPool = CreateIndexedElementArray(4, 0x1000, 0x400);
    root->vertexPool = CreateIndexedElementArray(sizeof(OctreeVertex), 0x1000, 0x400);
    root->facePool = CreateIndexedElementArray(sizeof(OctreeFace), 0x1000, 0x400);
    BuildOctreeNode(root, &root->node, root->buildTris->count, GetIndexedElementData(root->buildTris),
                    root->buildQuads->count, GetIndexedElementData(root->buildQuads));
    Z_Free(root->vertexRemap);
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
            minLength = 0.9961947f;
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
BOOL AddShapeToOctreeMesh(OctreeRoot *root, Actor *node) {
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
                ScaleVec(&tri->center, &tri->center, 0.33333334f);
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
                ScaleVec(&tri->center, &tri->center, 0.33333334f);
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

/**
 * @note Address: 0x800AA430
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * One of 8 real per-record-shape deserializer handlers reachable only
 * through game/sweep_data/sweep_data_8024B138.c's own `g_octreeVertexDecoders`
 * function-pointer table (see that file's own comment for the confirmed
 * indirect-call dispatch site). Copies 9 leading words (0x24 bytes) from
 * `src` into `dest`, then returns `src` advanced past them.
 */
void *fn_800AA430(void *dest, void *src) {
    u8 *d = (u8 *) dest;
    u8 *s = (u8 *) src;

    *(Word2Pair *) (d + 0x0) = *(Word2Pair *) (s + 0x0);
    *(u32 *) (d + 0x8) = *(u32 *) (s + 0x8);
    *(Word2Pair *) (d + 0xC) = *(Word2Pair *) (s + 0xC);
    *(u32 *) (d + 0x14) = *(u32 *) (s + 0x14);
    *(u32 *) (d + 0x18) = *(u32 *) (s + 0x18);
    *(u32 *) (d + 0x1C) = *(u32 *) (s + 0x1C);
    *(u32 *) (d + 0x20) = *(u32 *) (s + 0x20);

    return s + 0x24;
}

/**
 * @note Address: 0x800AA480
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Sibling of fn_800AA430 (see that function's own comment for the shared
 * dispatch-table context). Copies
 * 8 leading words (0x20 bytes) from `src` into `dest`, zero-fills
 * `dest`'s own trailing +0x20/+0x22 halfwords, and returns `src`
 * advanced past the consumed bytes.
 */
void *fn_800AA480(void *dest, void *src) {
    u8 *d = (u8 *) dest;
    u8 *s = (u8 *) src;

    *(Word2Pair *) (d + 0x0) = *(Word2Pair *) (s + 0x0);
    *(u32 *) (d + 0x8) = *(u32 *) (s + 0x8);
    *(Word2Pair *) (d + 0xC) = *(Word2Pair *) (s + 0xC);
    *(u32 *) (d + 0x14) = *(u32 *) (s + 0x14);
    *(u32 *) (d + 0x18) = *(u32 *) (s + 0x18);
    *(u32 *) (d + 0x1C) = *(u32 *) (s + 0x1C);
    *(u16 *) (d + 0x22) = 0;
    *(u16 *) (d + 0x20) = 0;

    return s + 0x20;
}

/**
 * @note Address: 0x800AA4D4
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Sibling of fn_800AA430 (see that function's own comment for the shared
 * dispatch-table context). Copies
 * 7 leading words (0x1c bytes) from `src` into `dest`, zero-fills
 * `dest`'s own trailing +0x1c/+0x1e/+0x20/+0x22 halfwords, and returns
 * `src` advanced past the consumed bytes.
 */
void *fn_800AA4D4(void *dest, void *src) {
    u8 *d = (u8 *) dest;
    u8 *s = (u8 *) src;

    *(Word2Pair *) (d + 0x0) = *(Word2Pair *) (s + 0x0);
    *(u32 *) (d + 0x8) = *(u32 *) (s + 0x8);
    *(Word2Pair *) (d + 0xC) = *(Word2Pair *) (s + 0xC);
    *(u32 *) (d + 0x14) = *(u32 *) (s + 0x14);
    *(u32 *) (d + 0x18) = *(u32 *) (s + 0x18);
    *(u16 *) (d + 0x22) = 0;
    *(u16 *) (d + 0x20) = 0;
    *(u16 *) (d + 0x1E) = 0;
    *(u16 *) (d + 0x1C) = 0;

    return s + 0x1C;
}

/**
 * @note Address: 0x800AA528
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Sibling of fn_800AA430 (see that function's own comment for the shared
 * dispatch-table context). Copies
 * 6 leading words (0x18 bytes) from `src` into `dest`, zero-fills
 * `dest`'s own trailing +0x18..+0x22 halfwords, and returns `src`
 * advanced past the consumed bytes.
 */
void *fn_800AA528(void *dest, void *src) {
    u8 *d = (u8 *) dest;
    u8 *s = (u8 *) src;

    *(Word2Pair *) (d + 0x0) = *(Word2Pair *) (s + 0x0);
    *(u32 *) (d + 0x8) = *(u32 *) (s + 0x8);
    *(Word2Pair *) (d + 0xC) = *(Word2Pair *) (s + 0xC);
    *(u32 *) (d + 0x14) = *(u32 *) (s + 0x14);
    *(u16 *) (d + 0x22) = 0;
    *(u16 *) (d + 0x20) = 0;
    *(u16 *) (d + 0x1E) = 0;
    *(u16 *) (d + 0x1C) = 0;
    *(u16 *) (d + 0x1A) = 0;
    *(u16 *) (d + 0x18) = 0;

    return s + 0x18;
}

/**
 * @note Address: 0x800AA57C
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Sibling of fn_800AA430 (see that function's own comment for the shared
 * dispatch-table context). Copies
 * 5 leading words straight through
 * (+0x0..+0x10), then 3 more words shifted 4 bytes forward in `dest`
 * (`src`'s own +0x14/+0x18/+0x1c land at `dest`'s own +0x18/+0x1c/+0x20)
 * - `dest`'s own +0x14 is a genuine gap, never written by this handler.
 * Returns `src` advanced past the consumed bytes.
 */
void *fn_800AA57C(void *dest, void *src) {
    u8 *d = (u8 *) dest;
    u8 *s = (u8 *) src;

    *(Word2Pair *) (d + 0x0) = *(Word2Pair *) (s + 0x0);
    *(u32 *) (d + 0x8) = *(u32 *) (s + 0x8);
    *(Word2Pair *) (d + 0xC) = *(Word2Pair *) (s + 0xC);
    *(u32 *) (d + 0x18) = *(u32 *) (s + 0x14);
    *(u32 *) (d + 0x1C) = *(u32 *) (s + 0x18);
    *(u32 *) (d + 0x20) = *(u32 *) (s + 0x1C);

    return s + 0x20;
}

/**
 * @note Address: 0x800AA5C4
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Sibling of fn_800AA430 (see that function's own comment for the shared
 * dispatch-table context). Copies
 * 5 leading words straight through
 * (+0x0..+0x10), then 2 more words shifted 4 bytes forward in `dest`
 * (`src`'s own +0x14/+0x18 land at `dest`'s own +0x18/+0x1c, leaving
 * `dest`'s own +0x14 unwritten like fn_800AA57C above), zero-fills
 * `dest`'s own trailing +0x20/+0x22 halfwords, and returns `src`
 * advanced past the consumed bytes.
 */
void *fn_800AA5C4(void *dest, void *src) {
    u8 *d = (u8 *) dest;
    u8 *s = (u8 *) src;

    *(Word2Pair *) (d + 0x0) = *(Word2Pair *) (s + 0x0);
    *(u32 *) (d + 0x8) = *(u32 *) (s + 0x8);
    *(Word2Pair *) (d + 0xC) = *(Word2Pair *) (s + 0xC);
    *(u32 *) (d + 0x18) = *(u32 *) (s + 0x14);
    *(u32 *) (d + 0x1C) = *(u32 *) (s + 0x18);
    *(u16 *) (d + 0x22) = 0;
    *(u16 *) (d + 0x20) = 0;

    return s + 0x1C;
}

/**
 * @note Address: 0x800AA610
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Sibling of fn_800AA430 (see that function's own comment for the shared
 * dispatch-table context). Copies
 * 5 leading words straight through
 * (+0x0..+0x10), then 1 more word shifted 4 bytes forward in `dest`
 * (`src`'s own +0x14 lands at `dest`'s own +0x18, leaving `dest`'s own
 * +0x14 unwritten like fn_800AA57C above), zero-fills `dest`'s own
 * trailing +0x1c..+0x22 halfwords, and returns `src` advanced past the
 * consumed bytes.
 */
void *fn_800AA610(void *dest, void *src) {
    u8 *d = (u8 *) dest;
    u8 *s = (u8 *) src;

    *(Word2Pair *) (d + 0x0) = *(Word2Pair *) (s + 0x0);
    *(u32 *) (d + 0x8) = *(u32 *) (s + 0x8);
    *(Word2Pair *) (d + 0xC) = *(Word2Pair *) (s + 0xC);
    *(u32 *) (d + 0x18) = *(u32 *) (s + 0x14);
    *(u16 *) (d + 0x22) = 0;
    *(u16 *) (d + 0x20) = 0;
    *(u16 *) (d + 0x1E) = 0;
    *(u16 *) (d + 0x1C) = 0;

    return s + 0x18;
}

/**
 * @note Address: 0x800AA65C
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Sibling of fn_800AA430 (see that function's own comment for the shared
 * dispatch-table context). Copies
 * 5 leading words (+0x0..+0x10) - `src`
 * is never read past +0x10, so `dest`'s own +0x14 stays unwritten same
 * as fn_800AA57C/fn_800AA5C4/fn_800AA610 above, just without the shift
 * since there's no trailing field left to shift down. Zero-fills
 * `dest`'s own trailing +0x18..+0x22 halfwords, and returns `src`
 * advanced past the consumed bytes.
 */
void *fn_800AA65C(void *dest, void *src) {
    u8 *d = (u8 *) dest;
    u8 *s = (u8 *) src;

    *(Word2Pair *) (d + 0x0) = *(Word2Pair *) (s + 0x0);
    *(u32 *) (d + 0x8) = *(u32 *) (s + 0x8);
    *(Word2Pair *) (d + 0xC) = *(Word2Pair *) (s + 0xC);
    *(u16 *) (d + 0x22) = 0;
    *(u16 *) (d + 0x20) = 0;
    *(u16 *) (d + 0x1E) = 0;
    *(u16 *) (d + 0x1C) = 0;
    *(u16 *) (d + 0x1A) = 0;
    *(u16 *) (d + 0x18) = 0;

    return s + 0x14;
}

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
            f32 negMax = -3.4028235e+38f;
            f32 max = 3.4028235e+38f;

            root->node.min.x = max;
            root->node.min.y = max;
            root->node.min.z = max;
            root->node.max.x = negMax;
            root->node.max.y = negMax;
            root->node.max.z = negMax;
        }
        Z_Free(root);
    }
}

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
    OctreeRoot *root = Z_Malloc(sizeof(OctreeRoot));

    if (root != NULL) {
        memset(root, 0, sizeof(OctreeRoot));
        SplatVec(&root->node.min, 3.4028235e+38f);
        SplatVec(&root->node.max, -3.4028235e+38f);
    }
    return root;
}
