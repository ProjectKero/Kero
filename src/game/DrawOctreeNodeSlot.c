#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawOctreeNodeSlot.h"

/* Sends vertex index `val` once for each of the `fixed` indexed attributes
 * (position, normal and, with vertex colors, color), then once for each of
 * the `count` texture coordinate sets. */
#define WRITE_VTX_BYTE(val, fixed, count)                    \
    do {                                                      \
        s32 _i;                                               \
        for (_i = 0; _i < (fixed); _i++) {                      \
            *(u8 *) 0xCC008000 = (val);                          \
        }                                                      \
        for (_i = 0; _i < (s32) (count); _i++) {                \
            *(u8 *) 0xCC008000 = (val);                          \
        }                                                      \
    } while (0)

/**
 * @note Address: 0x800A63DC
 * @note Size: 0xB2C
 * @note Match: 95.04% (fuzzy)
 *
 * Draws a render node's faces of draw slot `slot`: points GX at the
 * node's vertex pool for positions, normals, colors (with `hasColor`) and
 * `texGenCount` texture coordinate sets, then sends the slot's triangles and
 * quads as vertex indices.
 *
 * NonMatching: register allocation; this build needs one more callee-saved
 * register than retail across the unrolled index writes.
 */
void DrawOctreeNodeSlot(OctreeNode *node, s32 slot, s32 texGenCount, BOOL hasColor) {
    s32 i;
    u8 triCount, quadCount;
    u8 *vtx;

    GXSetArray(GX_VA_POS, &node->vertices->pos, sizeof(OctreeVertex));
    GXSetArray(GX_VA_NRM, &node->vertices->normal, sizeof(OctreeVertex));
    if (hasColor) {
        GXSetArray(GX_VA_CLR0, &node->vertices->color, sizeof(OctreeVertex));
    }
    for (i = 0; i < texGenCount; i++) {
        GXSetArray(GX_VA_TEX0 + i, node->vertices->texCoords[i], sizeof(OctreeVertex));
    }

    triCount = node->slotTriCount[slot];
    if ((s32) triCount > 0) {
        vtx = (u8 *) node->slotTris[slot];
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, triCount * 3);
        if (hasColor) {
            for (i = 0; i < (s32) triCount; i++) {
                WRITE_VTX_BYTE(vtx[0], 3, texGenCount);
                WRITE_VTX_BYTE(vtx[1], 3, texGenCount);
                WRITE_VTX_BYTE(vtx[2], 3, texGenCount);
                vtx += 4;
            }
        } else {
            for (i = 0; i < (s32) triCount; i++) {
                WRITE_VTX_BYTE(vtx[0], 2, texGenCount);
                WRITE_VTX_BYTE(vtx[1], 2, texGenCount);
                WRITE_VTX_BYTE(vtx[2], 2, texGenCount);
                vtx += 4;
            }
        }
        GXEnd();
    }

    quadCount = node->slotQuadCount[slot];
    if ((s32) quadCount > 0) {
        vtx = (u8 *) node->slotQuads[slot];
        GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
        if (hasColor) {
            for (i = 0; i < (s32) quadCount; i++) {
                WRITE_VTX_BYTE(vtx[0], 3, texGenCount);
                WRITE_VTX_BYTE(vtx[1], 3, texGenCount);
                WRITE_VTX_BYTE(vtx[2], 3, texGenCount);
                WRITE_VTX_BYTE(vtx[3], 3, texGenCount);
                vtx += 4;
            }
            GXEnd();
        } else {
            for (i = 0; i < (s32) quadCount; i++) {
                WRITE_VTX_BYTE(vtx[0], 2, texGenCount);
                WRITE_VTX_BYTE(vtx[1], 2, texGenCount);
                WRITE_VTX_BYTE(vtx[2], 2, texGenCount);
                WRITE_VTX_BYTE(vtx[3], 2, texGenCount);
                vtx += 4;
            }
            GXEnd();
        }
    }
}

#undef WRITE_VTX_BYTE
