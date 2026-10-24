#include <dolphin/types.h>
#include <stddef.h>

#include "game/Actor.h"
#include "game/RenderPipeline.h"
#include "game/DrawShapePrimitiveListed.h"
#include "game/ShapeRecord.h"
#include "game/DrawPrimitiveStreams.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"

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

/* The vertex data of `prim`. */
static inline u8 *PrimitiveVertices(ShapePrimitive *prim) {
    return (u8 *) prim->vertices;
}

/**
 * @note Address: 0x80059F58
 * @note Size: 0x3D4
 * @note Match: 99.94% (fuzzy) 3 (objcmp) 3 (rawdiff) equivalent
 *
 * DrawShapePrimitive without the reflection centering, for a node whose
 * extra data has a non-zero byte at +0x28: instead of binding the
 * primitive's texture it hands that extra data to SetDrawItemList (so the
 * extra data is a draw item list; the byte says it is set up). Draws the
 * primitive's own vertices the same way, through the hook in `Actor.callback`.
 *
 * NonMatching: register numbering only. The separate-UV branch's stride is
 * a local, as retail's; the plain branch's quad count takes r25 for
 * retail's r27 (the 1.3.2 oracle's search numbers it with the temporaries).
 */
void DrawShapePrimitiveListed(Actor *node, void *item) {
    ShapePrimitive *prim = item;
    ActorDrawHook hook;
    s32 hasColor;
    s32 uvSetCount;
    u16 *stream;
    s32 i;
    s32 uvOffset;
    u8 *vertices;

    if (*(u8 *) ((u8 *) node->extraData + 0x28) != 0) {
        SetDrawItemList(node->extraData);
    } else {
        BindTexture(prim->textureId);
    }
    hook = node->callback;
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
            u8 *uv;
            s32 stride;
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
            stride = uvSetCount * 4;
            stream += prim->uvCount * uvSetCount * 2;
            for (i = 0; i < uvSetCount; i++) {
                SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
                GXSetArray(i + GX_VA_TEX0, uv, stride);
                uv += 4;
            }
            FlushChannelState();
            triangleCount = stream[0];
            quadCount = stream[1];
            stream += 2;
            if (triangleCount > 0) {
                stream = g_triangleDrawFns[hasColor * 9 + 18 + uvSetCount](GX_VTXFMT0, triangleCount, stream);
            }
            if (quadCount > 0) {
                g_quadDrawFns[hasColor * 9 + 18 + uvSetCount](GX_VTXFMT0, quadCount, stream);
            }
        } else {
            s32 stride;
            s32 triangleCount;
            s32 quadCount;

            vertices = PrimitiveVertices(prim);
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
                stream = g_triangleDrawFns[hasColor * 9 + uvSetCount](GX_VTXFMT0, triangleCount, stream);
            }
            if (quadCount > 0) {
                g_quadDrawFns[hasColor * 9 + uvSetCount](GX_VTXFMT0, quadCount, stream);
            }
        }
    }
}
