#include <dolphin/types.h>
#include "game/DrawWeightBlendedActor.h"
#include <dolphin/gx.h>
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/Message.h"
#include "game/TevStageSetters.h"
#include "game/SetChannelMtx.h"
#include "game/DrawEngineFlush.h"
#include "game/RenderPipelineState.h"
#include "game/ShapeRecord.h"
#include "game/WeightBlendedDrawData.h"


/* Writes one WGPIPE (0xCC008000) u16 vertex attribute value twice, then a
 * second value `count` more times - the exact real shape MWCC generated
 * (and unrolls by 8, with a scalar remainder loop, at -O4) for every one
 * of the 14 vertex-attribute-pair writes below. Kept as a macro (per
 * kero_m2c_playbook's "post-landing cleanup" note) so each call site gets
 * its own literal inline expansion, matching retail's real per-site
 * duplication instead of a shared-callee shape. */
#define WRITE_VTX_ATTR_PAIR(first, rep, count)               \
    do {                                                      \
        s32 _i;                                               \
        *(u16 *) 0xCC008000 = (first);                         \
        *(u16 *) 0xCC008000 = (first);                         \
        for (_i = 0; _i < (s32) (count); _i++) {                \
            *(u16 *) 0xCC008000 = (rep);                        \
        }                                                      \
    } while (0)

/**
 * @note Address: 0x8005435C
 * @note Size: 0xCB4
 * @note Match: 91.75% (fuzzy)
 *
 * `slot` is the node's WeightBlendedDrawData and `w` the ShapePrimitive
 * `item`. Binds a texture: if `slot->texMode != 1`, or it is 1 and
 * `slot->textureOverride` is -1, binds `w->textureId`; otherwise binds
 * the override (real disasm - the compare value stays live in the argument
 * register, not a re-read). If `node->callback` is NULL, or that callback
 * (called as `cb(node, item)`) returns nonzero: when `slot->texMode == 1`,
 * sets bit 0x1 of `g_renderState.unk6EB` (see InstallChannel6ScrollMtx's
 * identical statement), installs `slot->texMtx` as channel 6's matrix
 * (the 3rd register m2c's own first cut treated as an argument here is
 * `&g_renderState`, a leftover live value from the preceding statement,
 * not a real 3rd argument - SetChannelMtx only takes 2), and sets up
 * texcoord gen 0/tev order/tex-order-count for a single texture stage.
 *
 * Then, if `w->uvSetCount` (0-8) is positive and `w->flags` has
 * SHAPE_PRIMITIVE_SEPARATE_UVS (0x80), the mesh data at `w->vertices` is
 * in separate blocks: `w->vertexCount` 0x14-byte position/normal records
 * (GX arrays 9 and 0xA), then `w->uvCount` texture coordinate records of
 * `count * 4` bytes (one GX array per coordinate, 0xD + i, each `i * 4`
 * into the record, with a vertex format entry per coordinate via
 * SetVtxAttr), then a `{u16 triCount; u16 quadCount;}` record and the
 * index lists. (The first decompilation pointed the coordinate arrays at
 * the positions and read the counts from the start of the coordinate
 * block, drawing garbage triangles.) It walks `triCount` six-u16 vertex
 * records (3 attribute pairs, each written as WRITE_VTX_ATTR_PAIR) inside
 * a GX_TRIANGLES batch, then `quadCount` eight-u16 records (4 pairs)
 * inside a GX_QUADS batch.
 *
 * Otherwise the records are interleaved: `w->vertexCount` records of
 * `count*4+0x14` bytes (truncated to a u8 for GXSetArray) hold the
 * position, normal and coordinates, followed by the same counts; each
 * vertex is then a single u16 index used for every attribute (triangles
 * 3 u16s, quads 4).
 *
 * Confirmed via full ground-truth disasm - every field offset, call
 * argument and loop shape checked directly against
 * build/GKREB2/asm/auto_01_8005435C_text.s. NonMatching: real field/
 * struct names beyond the confirmed offsets are unconfirmed, and the
 * many spill/reload round-trips through this many inlined vertex writes
 * are not expected to land register-exact on a first pass.
 */
void DrawWeightBlendedActor(Actor *node, void *item) {
    WeightBlendedDrawData *slot = node->extraData;
    ShapePrimitive *w = (ShapePrimitive *) item;
    s32 (*cb)(void *, void *);
    s32 weightCount;

    if ((s32) slot->texMode != 1) {
        BindTextTexture(w->textureId);
    } else {
        s16 texId = slot->textureOverride;
        if (texId == -1) {
            BindTextTexture(w->textureId);
        } else {
            BindTextTexture(texId);
        }
    }

    cb = (s32 (*)(void *, void *)) node->callback;
    if (cb == NULL || cb(node, item) != 0) {
        if ((s32) slot->texMode == 1) {
            g_renderState.unk6EB = g_renderState.unk6EB | 1;
            SetChannelMtx(6, slot->texMtx);
            DisableTexCoordGen(0, 0, 4, 0x1E);
            SetTevOrder(0, 0, 0, 4);
            SetTexCoordGenCount(1);
        }

        ClearVtxDesc(0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX16, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);

        weightCount = w->uvSetCount;
        if (weightCount > 0 && (w->flags & 0x80)) {
            u8 *arrays = (u8 *) w->vertices;
            u8 *texCoords = arrays + w->vertexCount * 0x14;
            u16 *header;
            u16 *vtx;
            u16 triCount, quadCount;
            s32 i;

            GXSetArray(9, arrays, 0x14);
            GXSetArray(0xA, arrays + 0xC, 0x14);
            header = (u16 *) (texCoords + (w->uvCount * weightCount << 2));
            for (i = 0; i < weightCount; i++) {
                SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
                GXSetArray(i + 0xD, texCoords, (u8) (weightCount * 4));
                texCoords += 4;
            }

            FlushChannelState();
            triCount = header[0];
            quadCount = header[1];
            vtx = header + 2;

            if ((s32) triCount > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, triCount * 3);
                for (i = 0; i < (s32) triCount; i++) {
                    WRITE_VTX_ATTR_PAIR(vtx[0], vtx[1], weightCount);
                    WRITE_VTX_ATTR_PAIR(vtx[2], vtx[3], weightCount);
                    WRITE_VTX_ATTR_PAIR(vtx[4], vtx[5], weightCount);
                    vtx += 6;
                }
                GXEnd();
            }

            if ((s32) quadCount > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
                for (i = 0; i < (s32) quadCount; i++) {
                    WRITE_VTX_ATTR_PAIR(vtx[0], vtx[1], weightCount);
                    WRITE_VTX_ATTR_PAIR(vtx[2], vtx[3], weightCount);
                    WRITE_VTX_ATTR_PAIR(vtx[4], vtx[5], weightCount);
                    WRITE_VTX_ATTR_PAIR(vtx[6], vtx[7], weightCount);
                    vtx += 8;
                }
                GXEnd();
            }
        } else {
            u8 *arrays = (u8 *) w->vertices;
            u8 stride = (u8) (weightCount * 4 + 0x14);
            u16 *header;
            u16 *vtx;
            u16 triCount, quadCount;
            s32 i;

            GXSetArray(9, arrays, stride);
            GXSetArray(0xA, arrays + 0xC, stride);
            for (i = 0; i < weightCount; i++) {
                SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
                GXSetArray(i + 0xD, arrays + 0x14 + i * 4, stride);
            }

            FlushChannelState();
            header = (u16 *) (arrays + stride * w->vertexCount);
            triCount = header[0];
            quadCount = header[1];
            vtx = header + 2;

            if ((s32) triCount > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, triCount * 3);
                for (i = 0; i < (s32) triCount; i++) {
                    WRITE_VTX_ATTR_PAIR(vtx[0], vtx[0], weightCount);
                    WRITE_VTX_ATTR_PAIR(vtx[1], vtx[1], weightCount);
                    WRITE_VTX_ATTR_PAIR(vtx[2], vtx[2], weightCount);
                    vtx += 3;
                }
                GXEnd();
            }

            if ((s32) quadCount > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
                for (i = 0; i < (s32) quadCount; i++) {
                    WRITE_VTX_ATTR_PAIR(vtx[0], vtx[0], weightCount);
                    WRITE_VTX_ATTR_PAIR(vtx[1], vtx[1], weightCount);
                    WRITE_VTX_ATTR_PAIR(vtx[2], vtx[2], weightCount);
                    WRITE_VTX_ATTR_PAIR(vtx[3], vtx[3], weightCount);
                    vtx += 4;
                }
                GXEnd();
            }
        }
    }
}

#undef WRITE_VTX_ATTR_PAIR
