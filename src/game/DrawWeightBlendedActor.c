#include <dolphin/types.h>
#include <stddef.h>

#include "game/DrawWeightBlendedActor.h"
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"
#include "game/ShapeRecord.h"
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXVert.h>
#include "game/Actor.h"
#include "game/VertexFormats.h"
#include <dolphin/mtx.h>

/* The extra data DrawWeightBlendedActor reads from its node. Only the
 * fields that function reads are known; the owning actor type is not. */
typedef struct WeightBlendedDrawData {
    u8 pad00[4];
    u8 texMode;           /* 0x04: 1 = scrolling texture (texMtx on channel 6, textureOverride if not -1) */
    u8 pad05[3];
    s16 textureOverride;  /* 0x08: texture to bind instead of the item's, -1 for none */
    u8 pad0A[0x50 - 0xA];
    Mtx44 texMtx;         /* 0x50: channel 6 texture matrix when texMode == 1 */
} WeightBlendedDrawData;

/* Registers interleaved array 0xD + i for each of `weightCount` coordinates,
 * each `i * 4` into the 0x14-byte header of a `stride`-byte record. */
static inline void SetInterleavedWeightArrays(u8 *arrays, s32 stride, s32 weightCount) {
    s32 i;
    s32 off;

    for (i = 0, off = 0; i < weightCount; i++, off += 4) {
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
        GXSetArray(i + 0xD, &arrays[off + 0x14], stride);
    }
}

/* The separate texture coordinate rows that follow `prim`'s `vertexCount`
 * 0x14-byte position/normal records at `records`. */
static inline u8 *SeparateUvRows(u8 *records, ShapePrimitive *prim) {
    return records + prim->vertexCount * 0x14;
}

/**
 * @note Address: 0x8005435C
 * @note Size: 0xCB4
 *
 * `slot` is the node's WeightBlendedDrawData and `w` the ShapePrimitive
 * `item`. Binds a texture: `slot->textureOverride` when `slot->texMode` is
 * 1 and the override is not -1, otherwise `w->textureId`. If
 * `node->callback` is NULL, or it returns nonzero for `(node, item)`: when
 * `slot->texMode == 1`, sets bit 0x1 of `g_renderState.texMtxSlotMask` (as
 * InstallChannel6ScrollMtx does), installs `slot->texMtx` as channel 6's
 * matrix, and sets up texcoord gen 0/tev order/tex-order-count for a
 * single texture stage.
 *
 * Then, if `w->uvSetCount` (0-8) is positive and `w->flags` has
 * SHAPE_PRIMITIVE_SEPARATE_UVS (0x80), the mesh data at `w->vertices` is
 * in separate blocks: `w->vertexCount` 0x14-byte position/normal records
 * (GX arrays 9 and 0xA), then `w->uvCount` texture coordinate records of
 * `count * 4` bytes (one GX array per coordinate, 0xD + i, each `i * 4`
 * into the record, with a vertex format entry per coordinate via
 * SetVtxAttr), then a `{u16 triCount; u16 quadCount;}` record and the
 * index lists. It walks `triCount` six-u16 vertex records inside a
 * GX_TRIANGLES batch, then `quadCount` eight-u16 records inside a GX_QUADS
 * batch; each pair of u16s is one vertex: its position and normal index,
 * then its texture coordinate index once per coordinate.
 *
 * Otherwise the records are interleaved: `w->vertexCount` records of
 * `count*4+0x14` bytes (truncated to a u8 for GXSetArray) hold the
 * position, normal and coordinates, followed by the same counts; each
 * vertex is then a single u16 index used for every attribute (triangles
 * 3 u16s, quads 4).
 */
void DrawWeightBlendedActor(Actor *node, void *item) {
    WeightBlendedDrawData *slot = node->extraData;
    ShapePrimitive *w = item;
    s32 i;
    u8 *texCoords;
    u8 *arrays;
    u16 triCount;
    u16 quadCount;
    s32 k;
    u16 *vtx;
    s32 weightCount;
    s32 stride;

    switch (slot->texMode) {
    case 1:
        if (slot->textureOverride != -1) {
            BindTexture(slot->textureOverride);
        } else {
            BindTexture(w->textureId);
        }
        break;
    default:
        BindTexture(w->textureId);
        break;
    }

    if (node->callback == NULL || node->callback(node, item)) {
        switch (slot->texMode) {
        case 1:
            g_renderState.texMtxSlotMask |= 1;
            SetChannelMtx(RS_MTX_TEX_FIRST, slot->texMtx);
            DisableTexCoordGen(0, 0, 4, 0x1E);
            SetTevOrder(0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
            SetTexCoordGenCount(1);
            break;
        }

        SetIndexedPosNrmVtxFormat();

        weightCount = w->uvSetCount;
        if (weightCount > 0 && (w->flags & SHAPE_PRIMITIVE_SEPARATE_UVS)) {
            u16 *indices;
            u16 triangleCount;

            arrays = (u8 *) w->vertices;
            texCoords = SeparateUvRows(arrays, w);
            GXSetArray(9, arrays, 0x14);
            GXSetArray(0xA, arrays + 0xC, 0x14);
            indices = (u16 *) (texCoords + (w->uvCount * weightCount << 2));
            for (i = 0; i < weightCount; i++) {
                SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
                GXSetArray(GX_VA_TEX0 + i, texCoords + i * 4, weightCount * 4);
            }

            FlushChannelState();
            triangleCount = indices[0];
            quadCount = indices[1];
            indices += 2;

            if ((s32) triangleCount > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, triangleCount * 3);
                for (i = 0; i < triangleCount; i++) {
                    GXPosition1x16(indices[0]);
                    GXNormal1x16(indices[0]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(indices[1]);
                    }
                    GXPosition1x16(indices[2]);
                    GXNormal1x16(indices[2]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(indices[3]);
                    }
                    GXPosition1x16(indices[4]);
                    GXNormal1x16(indices[4]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(indices[5]);
                    }
                    indices += 6;
                }
                GXEnd();
            }

            if ((s32) quadCount > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
                for (i = 0; i < quadCount; i++) {
                    GXPosition1x16(indices[0]);
                    GXNormal1x16(indices[0]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(indices[1]);
                    }
                    GXPosition1x16(indices[2]);
                    GXNormal1x16(indices[2]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(indices[3]);
                    }
                    GXPosition1x16(indices[4]);
                    GXNormal1x16(indices[4]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(indices[5]);
                    }
                    GXPosition1x16(indices[6]);
                    GXNormal1x16(indices[6]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(indices[7]);
                    }
                    indices += 8;
                }
                GXEnd();
            }
        } else {
            arrays = (u8 *) w->vertices;
            stride = weightCount * 4 + 0x14;
            GXSetArray(9, arrays, stride);
            GXSetArray(0xA, arrays + 0xC, stride);
            SetInterleavedWeightArrays(arrays, stride, weightCount);

            FlushChannelState();
            vtx = (u16 *) (arrays + stride * w->vertexCount);
            triCount = vtx[0];
            quadCount = vtx[1];
            vtx += 2;

            if ((s32) triCount > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, triCount * 3);
                for (i = 0; i < triCount; i++) {
                    GXPosition1x16(vtx[0]);
                    GXNormal1x16(vtx[0]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(vtx[0]);
                    }
                    GXPosition1x16(vtx[1]);
                    GXNormal1x16(vtx[1]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(vtx[1]);
                    }
                    GXPosition1x16(vtx[2]);
                    GXNormal1x16(vtx[2]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(vtx[2]);
                    }
                    vtx += 3;
                }
                GXEnd();
            }

            if ((s32) quadCount > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
                for (i = 0; i < quadCount; i++) {
                    GXPosition1x16(vtx[0]);
                    GXNormal1x16(vtx[0]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(vtx[0]);
                    }
                    GXPosition1x16(vtx[1]);
                    GXNormal1x16(vtx[1]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(vtx[1]);
                    }
                    GXPosition1x16(vtx[2]);
                    GXNormal1x16(vtx[2]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(vtx[2]);
                    }
                    GXPosition1x16(vtx[3]);
                    GXNormal1x16(vtx[3]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(vtx[3]);
                    }
                    vtx += 4;
                }
                GXEnd();
            }
        }
    }
}
