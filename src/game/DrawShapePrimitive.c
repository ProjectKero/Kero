#include <dolphin/types.h>
#include <stddef.h>

#include "game/RenderPipeline.h"
#include "game/DrawShapePrimitive.h"
#include "game/PsVec.h"
#include "game/ShapeRecord.h"
#include "game/Actor.h"
#include "game/DrawPrimitiveStreams.h"
#include "game/DepthSortedDrawList.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXVert.h"
#include "dolphin/mtx.h"
#include "dolphin/os/OSCache.h"

ExtraDrawFn g_extraDrawFns[2] = {(ExtraDrawFn) DrawShapePrimitiveIndexed, (ExtraDrawFn) DrawShapePrimitiveIndexed};

#pragma opt_common_subs off

/**
 * @note Address: 0x800AAFC0
 * @note Size: 0x258
 * @note Match: 98.40% (fuzzy) 9 (objcmp) 9 (rawdiff)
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
    u16 flags;
    u8 *data;
    u16 *indices;
    u16 *uvs;
    s32 i;

    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX16, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
    DCFlushRange(vertices, prim->vertexCount * 0x14);
    data = (u8 *) prim->vertices + prim->vertexCount * 0x14;
    flags = prim->flags;
    if (flags & SHAPE_PRIMITIVE_INDEXED_UVS) {
        u8 *afterUvs;

        uvs = (u16 *) data;
        afterUvs = data + prim->uvCount * 4;
        if (flags & SHAPE_PRIMITIVE_NEEDS_VERTEX_BUFFER) {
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
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, (prim->triangleCount * 3));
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
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, (prim->triangleCount * 3));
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
 * @note Match: 100%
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
    BindTexture(prim->textureId);
    DrawIndexedTriangles(node, item, vertices);
}

#pragma opt_common_subs reset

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
 * @note Match: 99.18% (fuzzy) 38 (objcmp) 38 (rawdiff) equivalent
 *
 * Draws a shape primitive from its own vertices. With
 * SHAPE_PRIMITIVE_REFLECTION_CENTERED, the reflection texgen is first
 * centered on the primitive's bounding box. Texture coordinates come from
 * the separate arrays after the vertices (SHAPE_PRIMITIVE_SEPARATE_UVS) or
 * from the tail of each vertex.
 *
 * NonMatching: register numbering only.
 */
void DrawShapePrimitive(Actor *node, void *item) {
    ShapePrimitive *prim = item;
    ActorDrawHook hook;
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
    BindTexture(prim->textureId);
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
                stream = g_triangleDrawFns[hasColor * 9 + 18 + uvSetCount](GX_VTXFMT0, triangleCount, stream);
            }
            if (quadCount > 0) {
                g_quadDrawFns[hasColor * 9 + 18 + uvSetCount](GX_VTXFMT0, quadCount, stream);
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
                stream = g_triangleDrawFns[hasColor * 9 + uvSetCount](GX_VTXFMT0, triangleCount, stream);
            }
            if (quadCount > 0) {
                g_quadDrawFns[hasColor * 9 + uvSetCount](GX_VTXFMT0, quadCount, stream);
            }
        }
    }
}

#pragma opt_common_subs reset

/**
 * @note Address: 0x800AAB18
 * @note Size: 0x4
 * @note Match: 100%
 *
 * Real no-op stub, not an unclaimed function.
 */
void DrawShapePrimitiveFlagged(Actor *node, void *item) {
}

/* Retail recomputes every repeated subexpression (GX_VA_TEX0 + i, the
 * stream-table index) at each use: this code was built without CSE. */
#pragma opt_common_subs off

/**
 * @note Address: 0x800AA834
 * @note Size: 0x2E4
 * @note Match: 99.65% (fuzzy) 11 (objcmp) 11 (rawdiff) equivalent
 *
 * Draws a shape primitive whose positions, normals and colors come from
 * `vertices` (a blended or skinned copy laid out like the primitive's own
 * vertices) rather than from the primitive; the texture coordinates and
 * index streams are still read from the primitive. Texture coordinates are
 * always drawn from separate arrays here, since `vertices` holds none.
 *
 * NonMatching: register numbering only (the texture-coordinate loop's
 * uv registers). The `scratch` array brings the residual from 13 to 11 raw diffs.
 */
void DrawShapePrimitiveWithVertices(Actor *node, void *item, void *vertices) {
    ShapePrimitive *prim = item;
    ShapePrimitiveVerticesDrawHook hook;
    s32 hasColor;
    /* Artificial register-allocator perturbation: `scratch[1]` holds the vertex
     * stride and `scratch[0]` the uv loop counter; no retail basis. */
    s32 scratch[2];
    s32 uvSetCount;

    BindTexture(prim->textureId);
    /* Retail passes the vertices as a third argument, which no hook reads. */
    hook = (ShapePrimitiveVerticesDrawHook) node->callback;
    if (hook == NULL || hook(node, item, vertices)) {
        scratch[1] = 0x14;
        hasColor = (prim->flags >> 1) & 1;
        if (hasColor) {
            scratch[1] = 0x18;
        }
        DCFlushRange(vertices, prim->vertexCount * scratch[1]);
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

            GXSetArray(GX_VA_POS, vertices, scratch[1]);
            GXSetArray(GX_VA_NRM, (u8 *) vertices + 0xC, scratch[1]);
            if (hasColor) {
                GXSetArray(GX_VA_CLR0, (u8 *) vertices + 0x14, scratch[1]);
                uvs = (u8 *) prim->vertices + prim->vertexCount * 0x18;
            } else {
                uvs = (u8 *) prim->vertices + prim->vertexCount * 0x14;
            }
            uv = uvs;
            stream = (u16 *) (uvs + prim->uvCount * uvSetCount * 4);
            for (scratch[0] = 0; scratch[0] < uvSetCount; scratch[0]++) {
                SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + scratch[0], GX_INDEX16, GX_TEX_ST, GX_S16, 10);
                GXSetArray(scratch[0] + GX_VA_TEX0, uv, uvSetCount * 4);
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
            u16 *stream;
            s32 triangleCount;
            s32 quadCount;

            GXSetArray(GX_VA_POS, vertices, scratch[1]);
            GXSetArray(GX_VA_NRM, (u8 *) vertices + 0xC, scratch[1]);
            if (hasColor) {
                GXSetArray(GX_VA_CLR0, (u8 *) vertices + 0x14, scratch[1]);
            }
            FlushChannelState();
            stream = (u16 *) ((u8 *) prim->vertices + scratch[1] * prim->vertexCount);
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

#pragma opt_common_subs reset

/**
 * @note Address: 0x800AA830
 * @note Size: 0x4
 * @note Match: 100%
 *
 * Real no-op stub. Confirmed caller is game/RenderSlotItems.c, which
 * calls this (with 3 arguments, all discarded) when a record's flags
 * bit 3 is set, instead of the sibling DrawShapePrimitiveWithVertices handler used
 * otherwise.
 */
void SkipAltShapePrimitive(Actor *node, void *item, void *vertices) {
}
