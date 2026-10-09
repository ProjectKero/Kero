#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/os.h>
#include "game/Actor.h"
#include "game/RenderPipeline.h"
#include "game/DrawShapePrimitive.h"
#include "game/DrawShapePrimitiveWithVertices.h"
#include "game/Message.h"
#include "game/ShapeRecord.h"
#include "game/ShapeStreamFns.h"

/* Retail recomputes every repeated subexpression (GX_VA_TEX0 + i, the
 * stream-table index) at each use: this code was built without CSE. */
#pragma opt_common_subs off

/**
 * @note Address: 0x800AA834
 * @note Size: 0x2E4
 * @note Match: 99.59% (fuzzy)
 *
 * Draws a shape primitive whose positions, normals and colors come from
 * `vertices` (a blended or skinned copy laid out like the primitive's own
 * vertices) rather than from the primitive; the texture coordinates and
 * index streams are still read from the primitive. Texture coordinates are
 * always drawn from separate arrays here, since `vertices` holds none.
 *
 * NonMatching: register numbering only (the texture-coordinate loop's
 * i/uv/stride registers).
 */
void DrawShapePrimitiveWithVertices(Actor *node, void *item, void *vertices) {
    ShapePrimitive *prim = item;
    ShapePrimitiveVerticesDrawHook hook;
    s32 hasColor;
    s32 stride;
    s32 uvSetCount;
    s32 i;

    BindTextTexture(prim->textureId);
    /* Retail passes the vertices as a third argument, which no hook reads. */
    hook = (ShapePrimitiveVerticesDrawHook) node->callback;
    if (hook == NULL || hook(node, item, vertices)) {
        stride = 0x14;
        hasColor = (prim->flags >> 1) & 1;
        if (hasColor) {
            stride = 0x18;
        }
        DCFlushRange(vertices, prim->vertexCount * stride);
        ClearVtxDesc(GX_VTXFMT0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX16, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
        if (hasColor) {
            SetVtxAttr(GX_VTXFMT0, GX_VA_CLR0, GX_INDEX16, GX_CLR_RGBA, GX_RGBA8, 0);
        }

        uvSetCount = prim->uvSetCount;
        if (uvSetCount > 0) {
            u16 *stream;
            u8 *uvs;
            u8 *uv;
            s32 triangleCount;
            s32 quadCount;

            GXSetArray(GX_VA_POS, vertices, stride);
            GXSetArray(GX_VA_NRM, (u8 *) vertices + 0xC, stride);
            if (hasColor) {
                GXSetArray(GX_VA_CLR0, (u8 *) vertices + 0x14, stride);
                uvs = (u8 *) prim->vertices + prim->vertexCount * 0x18;
            } else {
                uvs = (u8 *) prim->vertices + prim->vertexCount * 0x14;
            }
            uv = uvs;
            stream = (u16 *) (uvs + prim->uvCount * uvSetCount * 4);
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
            u16 *stream;
            s32 triangleCount;
            s32 quadCount;

            GXSetArray(GX_VA_POS, vertices, stride);
            GXSetArray(GX_VA_NRM, (u8 *) vertices + 0xC, stride);
            if (hasColor) {
                GXSetArray(GX_VA_CLR0, (u8 *) vertices + 0x14, stride);
            }
            FlushChannelState();
            stream = (u16 *) ((u8 *) prim->vertices + stride * prim->vertexCount);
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
