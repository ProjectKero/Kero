#include <dolphin/types.h>

#include "game/DrawOctreeNodeSlot.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "game/OctreeNode.h"

/* Retail recomputes each unrolled index loop's trip count inside the
 * face loop instead of hoisting it. */
#pragma opt_loop_invariants off

/* Sends vertex index `val` once for each of the `fixed` indexed attributes
 * (position, normal and, with vertex colors, color), then once for each of
 * the `count` texture coordinate sets. */
#define WRITE_VTX_BYTE(val, fixed, count)                    \
    do {                                                      \
        s32 _i;                                               \
        for (_i = 0; _i < (fixed); _i++) {                      \
            *(u8 *) 0xCC008000 = (val);                          \
        }                                                      \
        for (_i = 0; _i < (count); _i++) {                \
            *(u8 *) 0xCC008000 = (val);                          \
        }                                                      \
    } while (0)

/**
 * @note Address: 0x800A63DC
 * @note Size: 0xB2C
 * @note Match: 100%
 *
 * Draws a render node's faces of draw slot `slot`: points GX at the
 * node's vertex pool for positions, normals, colors (with `hasColor`) and
 * `texGenCount` texture coordinate sets, then sends the slot's triangles and
 * quads as vertex indices.
 */
void DrawOctreeNodeSlot(OctreeNode *node, s32 slot, s32 texGenCount, BOOL hasColor) {
    s32 i;
    u8 triCount, quadCount;
    u8 *tri;
    u8 *quad;

    GXSetArray(GX_VA_POS, &node->vertices->pos, sizeof(OctreeVertex));
    GXSetArray(GX_VA_NRM, &node->vertices->normal, sizeof(OctreeVertex));
    if (hasColor) {
        GXSetArray(GX_VA_CLR0, &node->vertices->color, sizeof(OctreeVertex));
    }
    for (i = 0; i < texGenCount; i++) {
        GXSetArray(GX_VA_TEX0 + i, &node->vertices->texCoords[i], sizeof(OctreeVertex));
    }

    triCount = node->slotTriCount[slot];
    if ((s32) triCount > 0) {
        tri = (u8 *) node->slotTris[slot];
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, triCount * 3);
        if (hasColor) {
            for (i = 0; i < triCount; i++, tri += 4) {
                WRITE_VTX_BYTE(tri[0], 3, texGenCount);
                WRITE_VTX_BYTE(tri[1], 3, texGenCount);
                WRITE_VTX_BYTE(tri[2], 3, texGenCount);
            }
        } else {
            for (i = 0; i < triCount; i++, tri += 4) {
                WRITE_VTX_BYTE(tri[0], 2, texGenCount);
                WRITE_VTX_BYTE(tri[1], 2, texGenCount);
                WRITE_VTX_BYTE(tri[2], 2, texGenCount);
            }
        }
        GXEnd();
    }

    quadCount = node->slotQuadCount[slot];
    if ((s32) quadCount > 0) {
        quad = (u8 *) node->slotQuads[slot];
        GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
        if (hasColor) {
            for (i = 0; i < quadCount; i++, quad += 4) {
                WRITE_VTX_BYTE(quad[0], 3, texGenCount);
                WRITE_VTX_BYTE(quad[1], 3, texGenCount);
                WRITE_VTX_BYTE(quad[2], 3, texGenCount);
                WRITE_VTX_BYTE(quad[3], 3, texGenCount);
            }
            GXEnd();
        } else {
            for (i = 0; i < quadCount; i++, quad += 4) {
                WRITE_VTX_BYTE(quad[0], 2, texGenCount);
                WRITE_VTX_BYTE(quad[1], 2, texGenCount);
                WRITE_VTX_BYTE(quad[2], 2, texGenCount);
                WRITE_VTX_BYTE(quad[3], 2, texGenCount);
            }
            GXEnd();
        }
    }
}

#undef WRITE_VTX_BYTE
