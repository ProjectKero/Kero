#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/Actor.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawShapePrimitive.h"
#include "game/Message.h"
#include "game/PsVec.h"
#include "game/ShapeRecord.h"
#include "game/ShapeStreamFns.h"

/* Retail recomputes every repeated subexpression (GX_VA_TEX0 + i, the
 * stream-table index) at each use: this code was built without CSE. */
#pragma opt_common_subs off

/* Points texture coordinate set i's array at offset 0x18 + i * 4 of each
 * `stride`-byte coloured vertex (after its position, normal and color). */
static inline void SetColoredVertexUvArrays(u8 *vertices, s32 uvSetCount, s32 stride) {
    s32 i;
    s32 uvOffset;

    for (i = 0, uvOffset = 0; i < uvSetCount; i++, uvOffset += 4) {
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
        GXSetArray(i + GX_VA_TEX0, &vertices[uvOffset + 0x18], stride);
    }
}

/**
 * @note Address: 0x800AAB1C
 * @note Size: 0x3FC
 *
 * Draws a shape primitive from its own vertices. With
 * SHAPE_PRIMITIVE_REFLECTION_CENTERED, the reflection texgen is first
 * centered on the primitive's bounding box. Texture coordinates come from
 * the separate arrays after the vertices (SHAPE_PRIMITIVE_SEPARATE_UVS) or
 * from the tail of each vertex.
 *
 * NonMatching: register numbering only.
 */
void DrawShapePrimitive(CollisionNode *node, void *item) {
    ShapePrimitive *prim = item;
    ShapePrimitiveDrawHook hook;
    s32 hasColor;
    s32 uvSetCount;
    s32 i;
    s32 uvOffset;
    u8 *vertices;

    if (prim->flags & SHAPE_PRIMITIVE_REFLECTION_CENTERED) {
        Vec center;

        MidpointVec(&center, &prim->min, &prim->max);
        SetReflectionCenter(&center);
    }
    BindTextTexture(prim->textureId);
    hook = (ShapePrimitiveDrawHook) ((Actor *) node)->callback;
    if (hook == NULL || hook(node, item)) {
        hasColor = (prim->flags >> 1) & 1;
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX16, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
        if (hasColor) {
            SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_INDEX16, GX_CLR_RGBA, GX_RGBA8, 0);
        }

        uvSetCount = prim->uvSetCount;
        if (uvSetCount > 0 && (prim->flags & SHAPE_PRIMITIVE_SEPARATE_UVS)) {
            u16 *stream;
            u8 *uv;
            s32 triangleCount;
            s32 quadCount;

            if (hasColor) {
                vertices = (u8 *) prim->vertices;
                stream = (u16 *) (vertices + prim->vertexCount * 0x18);
                GXSetArray(GX_VA_POS, vertices, 0x18);
                GXSetArray(GX_VA_NRM, vertices + 0xC, 0x18);
                GXSetArray(GX_VA_CLR0, vertices + 0x14, 0x18);
            } else {
                vertices = (u8 *) prim->vertices;
                stream = (u16 *) (vertices + prim->vertexCount * 0x14);
                GXSetArray(GX_VA_POS, vertices, 0x14);
                GXSetArray(GX_VA_NRM, vertices + 0xC, 0x14);
            }
            uv = (u8 *) stream;
            stream += prim->uvCount * uvSetCount * 2;
            for (i = 0; i < uvSetCount; i++) {
                SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
                GXSetArray(i + GX_VA_TEX0, uv, uvSetCount * 4);
                uv += 4;
            }
            FlushChannelState();
            triangleCount = stream[0];
            quadCount = stream[1];
            stream += 2;
            if (triangleCount > 0) {
                stream = g_shapeTriangleStreamFns[hasColor * 9 + 18 + uvSetCount](GX_VTXFMT0, triangleCount, stream);
            }
            if (quadCount > 0) {
                g_shapeQuadStreamFns[hasColor * 9 + 18 + uvSetCount](GX_VTXFMT0, quadCount, stream);
            }
        } else {
            s32 stride;
            u16 *stream;
            s32 triangleCount;
            s32 quadCount;

            vertices = (u8 *) prim->vertices;
            if (hasColor) {
                stride = uvSetCount * 4 + 0x18;
                GXSetArray(GX_VA_POS, vertices, stride);
                GXSetArray(GX_VA_NRM, vertices + 0xC, stride);
                GXSetArray(GX_VA_CLR0, vertices + 0x14, stride);
                SetColoredVertexUvArrays(vertices, uvSetCount, stride);
            } else {
                stride = uvSetCount * 4 + 0x14;
                GXSetArray(GX_VA_POS, vertices, stride);
                GXSetArray(GX_VA_NRM, vertices + 0xC, stride);
                for (uvOffset = i = 0; i < uvSetCount; i++, uvOffset += 4) {
                    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
                    GXSetArray(i + GX_VA_TEX0, &vertices[uvOffset + 0x14], stride);
                }
            }
            FlushChannelState();
            stream = (u16 *) (vertices + stride * prim->vertexCount);
            triangleCount = stream[0];
            quadCount = stream[1];
            stream += 2;
            if (triangleCount > 0) {
                stream = g_shapeTriangleStreamFns[hasColor * 9 + uvSetCount](GX_VTXFMT0, triangleCount, stream);
            }
            if (quadCount > 0) {
                g_shapeQuadStreamFns[hasColor * 9 + uvSetCount](GX_VTXFMT0, quadCount, stream);
            }
        }
    }
}
