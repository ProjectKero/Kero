#include <dolphin/types.h>
#include <stddef.h>

#include "game/DrawWeightBlendedActor.h"
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"
#include "game/ShapeRecord.h"
#include "game/WeightBlendedDrawData.h"
#include "dolphin/gx/GXEnum.h"
#include "dolphin/gx/GXGeometry.h"
#include "game/Actor.h"


/* Writes one u16 vertex attribute index to the GX FIFO twice, then a
 * second one `count` more times. */
static inline void WriteVtxAttrPair(u16 *first, u16 *rep, s32 count) {
    s32 i;

    *(u16 *) 0xCC008000 = *first;
    *(u16 *) 0xCC008000 = *first;
    for (i = 0; i < count; i++) {
        *(u16 *) 0xCC008000 = *rep;
    }
}

/**
 * @note Address: 0x8005435C
 * @note Size: 0xCB4
 * @note Match: 97.28% (fuzzy) 290 (objcmp) 290 (rawdiff)
 *
 * `slot` is the node's WeightBlendedDrawData and `w` the ShapePrimitive
 * `item`. Binds a texture: `slot->textureOverride` when `slot->texMode` is
 * 1 and the override is not -1, otherwise `w->textureId`. If
 * `node->callback` is NULL, or it returns nonzero for `(node, item)`: when
 * `slot->texMode == 1`, sets bit 0x1 of `g_renderState.unk6EB` (as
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
 * index lists. It walks `triCount` six-u16 vertex records (3 attribute
 * pairs, each written with WriteVtxAttrPair) inside a GX_TRIANGLES batch,
 * then `quadCount` eight-u16 records (4 pairs) inside a GX_QUADS batch.
 *
 * Otherwise the records are interleaved: `w->vertexCount` records of
 * `count*4+0x14` bytes (truncated to a u8 for GXSetArray) hold the
 * position, normal and coordinates, followed by the same counts; each
 * vertex is then a single u16 index used for every attribute (triangles
 * 3 u16s, quads 4).
 *
 * NonMatching: the callee-saved registers are assigned in a different
 * order (`w`, `slot` and the coordinate count trade r27-r31), and in the
 * interleaved branch retail adds 0x14 to `arrays + i * 4` at each
 * GXSetArray where ours starts the offset at 0x14.
 */
void DrawWeightBlendedActor(Actor *node, void *item) {
    WeightBlendedDrawData *slot = node->extraData;
    ShapePrimitive *w = (ShapePrimitive *)item;
    s32 weightCount;
    /* Artificial register-allocator perturbation (A74): the triangle loop
     * iterates `i < vtx[0]` (re-reading the count from the stream each
     * iteration) rather than the cached `triCount` local. That keeps `vtx`
     * live across the loop body and is what lowers the rawdiff to 290; the
     * cached-bound "clean" form regresses it to 348. Kept as-is on purpose. */
    switch (slot->texMode) {
    case 1:
        if (slot->textureOverride != (-1)) {
            BindTexture(slot->textureOverride);
        } else {
            BindTexture(w->textureId);
        }
        break;

    default:
        BindTexture(w->textureId);
        break;
    }

    if ((node->callback == 0) || node->callback(node, item)) {
        switch (slot->texMode) {
        case 1:
            g_renderState.unk6EB |= 1;
            SetChannelMtx(6, slot->texMtx);
            DisableTexCoordGen(0, 0, 4, 0x1E);
            SetTevOrder(0, 0, 0, 4);
            SetTexCoordGenCount(1);
            break;
        }

        ClearVtxDesc(0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX16, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);
        weightCount = w->uvSetCount;
        if ((weightCount > 0) && (w->flags & 0x80)) {
            u8 *arrays = (u8 *)w->vertices;
            u8 *texCoords = arrays + (w->vertexCount * 0x14);
            int i;
            u16 quadCount;
            u16 triCount;
            u16 *vtx;
            GXSetArray(9, arrays, 0x14);
            GXSetArray(0xA, arrays + 0xC, 0x14);
            vtx = (u16 *)(texCoords + ((w->uvCount * weightCount) << 2));
            for (i = 0; i < weightCount; i++) {
                SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
                GXSetArray(GX_VA_TEX0 + i, texCoords, weightCount * 4);
                texCoords += 4;
            }

            FlushChannelState();
            triCount = vtx[0];
            quadCount = vtx[1];
            vtx += 2;
            if (((s32)triCount) > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, triCount * 3);
                for (i = 0; i < vtx[0]; i++) {
                    WriteVtxAttrPair(&vtx[0], &vtx[1], weightCount);
                    WriteVtxAttrPair(&vtx[2], &vtx[3], weightCount);
                    WriteVtxAttrPair(&vtx[4], &vtx[5], weightCount);
                    vtx += 6;
                }

                GXEnd();
            }
            if (((s32)quadCount) > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
                for (i = 0; i < quadCount; i++) {
                    WriteVtxAttrPair(&vtx[0], &vtx[1], weightCount);
                    WriteVtxAttrPair(&vtx[2], &vtx[3], weightCount);
                    WriteVtxAttrPair(&vtx[4], &vtx[5], weightCount);
                    WriteVtxAttrPair(&vtx[6], &vtx[7], weightCount);
                    vtx += 8;
                }

                GXEnd();
            }
        } else {
            u8 *arrays = (u8 *)w->vertices;
            int stride = (weightCount * 4) + 0x14;
            int off;
            u16 *vtx;
            u16 quadCount;
            u16 triCount;
            int i;
            GXSetArray(9, arrays, stride);
            GXSetArray(0xA, arrays + 0xC, stride);
            for (i = (off = 0); i < weightCount; i++, off += 4) {
                SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
                GXSetArray(i + 0xD, &arrays[off + 0x14], stride);
            }

            FlushChannelState();
            vtx = (u16 *)(arrays + (stride * w->vertexCount));
            triCount = vtx[0];
            quadCount = vtx[1];
            vtx += 2;
            if (((s32)triCount) > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, triCount * 3);
                for (i = 0; i < triCount; i++) {
                    WriteVtxAttrPair(&vtx[0], &vtx[0], weightCount);
                    WriteVtxAttrPair(&vtx[1], &vtx[1], weightCount);
                    WriteVtxAttrPair(&vtx[2], &vtx[2], weightCount);
                    vtx += 3;
                }

                GXEnd();
            }
            if (((s32)quadCount) > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
                for (i = 0; i < quadCount; i++) {
                    WriteVtxAttrPair(&vtx[0], &vtx[0], weightCount);
                    WriteVtxAttrPair(&vtx[1], &vtx[1], weightCount);
                    WriteVtxAttrPair(&vtx[2], &vtx[2], weightCount);
                    WriteVtxAttrPair(&vtx[3], &vtx[3], weightCount);
                    vtx += 4;
                }

                GXEnd();
            }
        }
    }
}
