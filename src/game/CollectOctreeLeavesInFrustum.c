#include <dolphin/types.h>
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

extern const f32 kFltMax;
extern const f32 kNegFltMax;

/* Classifies the 8 box corners against the view's 6 planes: 1 if all are
 * inside, -1 if all are outside one plane, else 0. */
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
