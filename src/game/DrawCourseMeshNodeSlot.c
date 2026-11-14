#include <dolphin/types.h>

#include "game/DrawCourseMeshNodeSlot.h"
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXVert.h>
#include "game/CourseMeshNode.h"

#pragma opt_loop_invariants off

/* Sends vertex index `val` for position, normal and, with `color`, vertex
 * color, then once for each of the `count` texture coordinate sets. */
#define SEND_VERTEX(val, color, count)              \
    do {                                            \
        s32 _i;                                     \
        GXPosition1x8(val);                         \
        GXNormal1x8(val);                           \
        if (color) {                                \
            GXColor1x8(val);                        \
        }                                           \
        for (_i = 0; _i < (count); _i++) {          \
            GXTexCoord1x8(val);                     \
        }                                           \
    } while (0)

/**
 * @note Address: 0x800A63DC
 * @note Size: 0xB2C
 *
 * Draws a render node's faces of draw slot `slot`: points GX at the
 * node's vertex pool for positions, normals, colors (with `hasColor`) and
 * `texGenCount` texture coordinate sets, then sends the slot's triangles and
 * quads as vertex indices.
 */
void DrawCourseMeshNodeSlot(CourseMeshNode *node, s32 slot, s32 texGenCount, BOOL hasColor) {
    s32 i;
    u8 triCount, quadCount;
    u8 *tri;
    u8 *quad;

    GXSetArray(GX_VA_POS, &node->vertices->pos, sizeof(CourseMeshVertex));
    GXSetArray(GX_VA_NRM, &node->vertices->normal, sizeof(CourseMeshVertex));
    if (hasColor) {
        GXSetArray(GX_VA_CLR0, &node->vertices->color, sizeof(CourseMeshVertex));
    }
    for (i = 0; i < texGenCount; i++) {
        GXSetArray(GX_VA_TEX0 + i, &node->vertices->texCoords[i], sizeof(CourseMeshVertex));
    }

    triCount = node->slotTriCount[slot];
    if ((s32) triCount > 0) {
        tri = (u8 *) node->slotTris[slot].faces;
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, triCount * 3);
        if (hasColor) {
            for (i = 0; i < triCount; i++, tri += 4) {
                SEND_VERTEX(tri[0], TRUE, texGenCount);
                SEND_VERTEX(tri[1], TRUE, texGenCount);
                SEND_VERTEX(tri[2], TRUE, texGenCount);
            }
        } else {
            for (i = 0; i < triCount; i++, tri += 4) {
                SEND_VERTEX(tri[0], FALSE, texGenCount);
                SEND_VERTEX(tri[1], FALSE, texGenCount);
                SEND_VERTEX(tri[2], FALSE, texGenCount);
            }
        }
        GXEnd();
    }

    quadCount = node->slotQuadCount[slot];
    if ((s32) quadCount > 0) {
        quad = (u8 *) node->slotQuads[slot].faces;
        GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
        if (hasColor) {
            for (i = 0; i < quadCount; i++, quad += 4) {
                SEND_VERTEX(quad[0], TRUE, texGenCount);
                SEND_VERTEX(quad[1], TRUE, texGenCount);
                SEND_VERTEX(quad[2], TRUE, texGenCount);
                SEND_VERTEX(quad[3], TRUE, texGenCount);
            }
            GXEnd();
        } else {
            for (i = 0; i < quadCount; i++, quad += 4) {
                SEND_VERTEX(quad[0], FALSE, texGenCount);
                SEND_VERTEX(quad[1], FALSE, texGenCount);
                SEND_VERTEX(quad[2], FALSE, texGenCount);
                SEND_VERTEX(quad[3], FALSE, texGenCount);
            }
            GXEnd();
        }
    }
}

#undef SEND_VERTEX
