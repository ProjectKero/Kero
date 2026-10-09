#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "game/RenderPipeline.h"
#include "game/DrawShapePrimitiveIndexed.h"
#include "game/Message.h"
#include "game/PsVec.h"
#include "game/ShapeRecord.h"

#pragma opt_common_subs off
/**
 * @note Address: 0x800AAFC0
 * @note Size: 0x258
 * @note Match: 97.97% (fuzzy)
 *
 * Sends the primitive's `triangleCount` triangles: positions and normals
 * are indexed from `vertices` (0x14 bytes each) by one shared u16 per
 * corner; with SHAPE_PRIMITIVE_INDEXED_UVS each corner also carries a u16
 * index into the `uvCount` texture-coordinate pairs that follow the
 * vertices. The indices start 4 bytes into the data after the vertices
 * and their texture coordinates, past a further `unk24` bytes when the
 * primitive is skinned.
 *
 * NonMatching: register numbering (retail keeps `vertices` and the
 * texture-coordinate pointer in r29/r28, the reverse of this build).
 */
void DrawIndexedTriangles(Actor *node, void *item, void *vertices) {
    ShapePrimitive *prim = item;
    u8 *data;
    u16 *indices;
    u16 *uvs;
    s32 i;

    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX16, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
    DCFlushRange(vertices, prim->vertexCount * 0x14);
    data = (u8 *) prim->vertices + prim->vertexCount * 0x14;
    if (prim->flags & SHAPE_PRIMITIVE_INDEXED_UVS) {
        u8 *afterUvs;

        uvs = (u16 *) data;
        afterUvs = data + prim->uvCount * 4;
        if (prim->flags & SHAPE_PRIMITIVE_NEEDS_VERTEX_BUFFER) {
            indices = (u16 *) (afterUvs + prim->unk24);
        } else {
            indices = (u16 *) afterUvs;
        }
        indices += 2;
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
        FlushChannelState();
        GXSetArray(GX_VA_POS, vertices, 0x14);
        GXSetArray(GX_VA_NRM, (u8 *) vertices + 0xC, 0x14);
        GXSetArray(GX_VA_TEX0, uvs, 4);
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, (u16) (prim->triangleCount * 3));
        for (i = 0; i < prim->triangleCount; i++) {
            GXWGFifo.u16 = indices[0];
            GXWGFifo.u16 = indices[0];
            GXWGFifo.u16 = indices[1];
            GXWGFifo.u16 = indices[2];
            GXWGFifo.u16 = indices[2];
            GXWGFifo.u16 = indices[3];
            GXWGFifo.u16 = indices[4];
            GXWGFifo.u16 = indices[4];
            GXWGFifo.u16 = indices[5];
            indices += 6;
        }
    } else {
        if (prim->flags & SHAPE_PRIMITIVE_NEEDS_VERTEX_BUFFER) {
            indices = (u16 *) (data + prim->unk24);
        } else {
            indices = (u16 *) data;
        }
        indices += 2;
        FlushChannelState();
        GXSetArray(GX_VA_POS, vertices, 0x14);
        GXSetArray(GX_VA_NRM, (u8 *) vertices + 0xC, 0x14);
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, (u16) (prim->triangleCount * 3));
        for (i = 0; i < prim->triangleCount; i++) {
            GXWGFifo.u16 = indices[0];
            GXWGFifo.u16 = indices[0];
            GXWGFifo.u16 = indices[1];
            GXWGFifo.u16 = indices[1];
            GXWGFifo.u16 = indices[2];
            GXWGFifo.u16 = indices[2];
            indices += 3;
        }
    }
}
#pragma opt_common_subs reset

/* Retail recomputes every repeated subexpression here: this code was
 * built without CSE. */
#pragma opt_common_subs off
/**
 * @note Address: 0x800AAF18
 * @note Size: 0xA8
 *
 * Draws a primitive whose positions and normals come from `vertices` (see
 * DrawShapePrimitiveWithVertices) as indexed triangles: with
 * SHAPE_PRIMITIVE_REFLECTION_CENTERED the reflection texgen is first
 * centered on the bounding box, then the vertices are flushed and the
 * texture bound.
 */
void DrawShapePrimitiveIndexed(Actor *node, void *item, void *vertices) {
    ShapePrimitive *prim = item;

    if (prim->flags & SHAPE_PRIMITIVE_REFLECTION_CENTERED) {
        Vec center;

        MidpointVec(&center, &prim->min, &prim->max);
        SetReflectionCenter(&center);
    }
    DCFlushRange(vertices, prim->vertexCount * 0x14);
    BindTextTexture(prim->textureId);
    DrawIndexedTriangles(node, item, vertices);
}
#pragma opt_common_subs reset
