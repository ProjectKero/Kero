#include <dolphin/types.h>
#include <stddef.h>

#include "game/DrawWeightBlendedActor.h"
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"
#include "game/ShapeRecord.h"
#include "game/WeightBlendedDrawData.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXVert.h"
#include "game/Actor.h"
#include "game/VertexFormats.h"


/* Registers interleaved array 0xD + i for each of `weightCount` coordinates,
 * each `i * 4` into the 0x14-byte header of a `stride`-byte record. */
static inline void SetInterleavedWeightArrays(u8 *arrays, int stride, int weightCount) {
    int off;
    int i;

    for (i = 0, off = 0; i < weightCount; i++, off += 4) {
        SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
        GXSetArray(i + 0xD, &arrays[off + 0x14], stride);
    }
}

/**
 * @note Address: 0x8005435C
 * @note Size: 0xCB4
 * @note Match: 98.77% (fuzzy) 191 (objcmp) 191 (rawdiff) equivalent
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
    ShapePrimitive *w = (ShapePrimitive *) item;
    s32 weightCount;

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
            u8 *arrays = (u8 *) w->vertices;
            u8 *texCoords = arrays + w->vertexCount * 0x14;
            int i;
            u16 quadCount;
            u16 *vtx;
            u16 triCount;
            s32 k;

            GXSetArray(9, arrays, 0x14);
            GXSetArray(0xA, arrays + 0xC, 0x14);
            vtx = (u16 *) (texCoords + (w->uvCount * weightCount << 2));
            for (i = 0; i < weightCount; i++) {
                SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
                GXSetArray(GX_VA_TEX0 + i, texCoords, weightCount * 4);
                texCoords += 4;
            }

            FlushChannelState();
            triCount = vtx[0];
            quadCount = vtx[1];
            vtx += 2;

            if ((s32) triCount > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, triCount * 3);
                for (i = 0; i < triCount; i++) {
                    GXPosition1x16(vtx[0]);
                    GXNormal1x16(vtx[0]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(vtx[1]);
                    }
                    GXPosition1x16(vtx[2]);
                    GXNormal1x16(vtx[2]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(vtx[3]);
                    }
                    GXPosition1x16(vtx[4]);
                    GXNormal1x16(vtx[4]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(vtx[5]);
                    }
                    vtx += 6;
                }
                GXEnd();
            }

            if ((s32) quadCount > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
                for (i = 0; i < quadCount; i++) {
                    GXPosition1x16(vtx[0]);
                    GXNormal1x16(vtx[0]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(vtx[1]);
                    }
                    GXPosition1x16(vtx[2]);
                    GXNormal1x16(vtx[2]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(vtx[3]);
                    }
                    GXPosition1x16(vtx[4]);
                    GXNormal1x16(vtx[4]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(vtx[5]);
                    }
                    GXPosition1x16(vtx[6]);
                    GXNormal1x16(vtx[6]);
                    for (k = 0; k < weightCount; k++) {
                        GXTexCoord1x16(vtx[7]);
                    }
                    vtx += 8;
                }
                GXEnd();
            }
        } else {
            u8 *arrays = (u8 *) w->vertices;
            int stride = weightCount * 4 + 0x14;
            u16 *vtx;
            u16 quadCount, triCount;
            int i;
            s32 k;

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
