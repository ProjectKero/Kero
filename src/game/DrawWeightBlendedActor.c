#include <dolphin/types.h>
#include "game/DrawWeightBlendedActor.h"
#include <dolphin/gx.h>
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/Message.h"
#include "game/TevStageSetters.h"
#include "game/SetChannelMtx.h"
#include "game/DrawEngineFlush.h"
#include "game/RenderPipelineState.h"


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
 * Real slot pointer `slot = *(void **) (ctx + 0x74)`. Binds a
 * texture: if `slot->4 != 1`, or `slot->4 == 1` and `slot->8` (s16) is
 * -1, binds `widget->0xE`; otherwise binds `(s32) slot->8` itself (real
 * disasm - the compare value stays live in the argument register, not a
 * re-read of `widget->0xE`). If `ctx->0x78` is a null function pointer,
 * or that callback (called as `cb(ctx, widget)`) returns nonzero: when
 * `slot->4 == 1`, sets bit 0x1 of `g_renderState+0x6EB` (see
 * game/InstallChannel6ScrollMtx.c's identical statement), installs `slot+0x50` as
 * channel 6's matrix via `SetChannelMtx(6, slot+0x50)` (the 3rd register
 * m2c's own first cut treated as an argument here is `&g_renderState`,
 * a leftover live value from the immediately preceding statement, not a
 * real 3rd argument - SetChannelMtx only takes 2), and sets up texcoord
 * gen 0/tev order/tex-order-count for a single texture stage.
 *
 * Then, if `widget->0x2D` (the texture coordinate count, 0-8) is
 * positive and `widget->0xC` has bit 0x80 set, the mesh data at
 * `widget+0x30` is in separate blocks: `widget->0x1C` 0x14-byte
 * position/normal records (GX arrays 9 and 0xA), then `widget->0x28`
 * texture coordinate records of `count * 4` bytes (one GX array per
 * coordinate, 0xD + i, each `i * 4` into the record, with a vertex
 * format entry per coordinate via SetVtxAttr), then a
 * `{u16 triCount; u16 quadCount;}` record and the index lists. (The
 * first decompilation pointed the coordinate arrays at the positions and
 * read the counts from the start of the coordinate block, drawing
 * garbage triangles.) It walks `triCount` 0xC-byte vertex records (3 attribute pairs -
 * fields 0/2, 4/6, 8/A, each written as WRITE_VTX_ATTR_PAIR) inside a
 * GX_TRIANGLES batch, then `quadCount` 0x10-byte records (4 attribute
 * pairs - 0/2, 4/6, 8/A, C/E) inside a GX_QUADS batch.
 *
 * Otherwise the records are interleaved: `widget->0x1C` records of
 * `count*4+0x14` bytes (truncated to a u8 for GXSetArray) hold the
 * position, normal and coordinates, followed by the same counts; each
 * vertex is then a single u16 index used for every attribute (triangles
 * 6 bytes, quads 8).
 *
 * Confirmed via full ground-truth disasm - every field offset, call
 * argument and loop shape checked directly against
 * build/GKREB2/asm/auto_01_8005435C_text.s. NonMatching: real field/
 * struct names beyond the confirmed offsets are unconfirmed, and the
 * many spill/reload round-trips through this many inlined vertex writes
 * are not expected to land register-exact on a first pass.
 */
void DrawWeightBlendedActor(Actor *node, void *item) {
    u8 *slot = node->extraData;
    u8 *w = (u8 *) item;
    s32 (*cb)(void *, void *);
    s32 weightCount;

    if ((s32) *(u8 *) (slot + 4) != 1) {
        BindTextTexture(*(u16 *) (w + 0xE));
    } else {
        s16 texId = *(s16 *) (slot + 8);
        if (texId == -1) {
            BindTextTexture(*(u16 *) (w + 0xE));
        } else {
            BindTextTexture(texId);
        }
    }

    cb = *(s32 (**)(void *, void *)) ((u8 *) node + 0x78);
    if (cb == NULL || cb(node, item) != 0) {
        if ((s32) *(u8 *) (slot + 4) == 1) {
            g_renderState.unk6EB = g_renderState.unk6EB | 1;
            SetChannelMtx(6, (f32 (*)[4]) (slot + 0x50));
            DisableTexCoordGen(0, 0, 4, 0x1E);
            SetTevOrder(0, 0, 0, 4);
            SetTexCoordGenCount(1);
        }

        ClearVtxDesc(0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_INDEX16, GX_POS_XYZ, GX_F32, 0);
        SetVtxAttr(GX_VTXFMT0, GX_VA_NRM, GX_INDEX16, GX_NRM_XYZ, GX_S16, 0);

        weightCount = *(u8 *) (w + 0x2D);
        if (weightCount > 0 && (*(u16 *) (w + 0xC) & 0x80)) {
            u8 *arrays = w + 0x30;
            u8 *texCoords = arrays + *(u16 *) (w + 0x1C) * 0x14;
            u8 *header;
            u8 *vtx;
            u16 triCount, quadCount;
            s32 i;

            GXSetArray(9, arrays, 0x14);
            GXSetArray(0xA, arrays + 0xC, 0x14);
            header = texCoords + (*(u16 *) (w + 0x28) * weightCount << 2);
            for (i = 0; i < weightCount; i++) {
                SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
                GXSetArray(i + 0xD, texCoords, (u8) (weightCount * 4));
                texCoords += 4;
            }

            FlushChannelState();
            triCount = *(u16 *) (header + 0);
            quadCount = *(u16 *) (header + 2);
            vtx = header + 4;

            if ((s32) triCount > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, triCount * 3);
                for (i = 0; i < (s32) triCount; i++) {
                    WRITE_VTX_ATTR_PAIR(*(u16 *) (vtx + 0), *(u16 *) (vtx + 2), weightCount);
                    WRITE_VTX_ATTR_PAIR(*(u16 *) (vtx + 4), *(u16 *) (vtx + 6), weightCount);
                    WRITE_VTX_ATTR_PAIR(*(u16 *) (vtx + 8), *(u16 *) (vtx + 0xA), weightCount);
                    vtx += 0xC;
                }
                GXEnd();
            }

            if ((s32) quadCount > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
                for (i = 0; i < (s32) quadCount; i++) {
                    WRITE_VTX_ATTR_PAIR(*(u16 *) (vtx + 0), *(u16 *) (vtx + 2), weightCount);
                    WRITE_VTX_ATTR_PAIR(*(u16 *) (vtx + 4), *(u16 *) (vtx + 6), weightCount);
                    WRITE_VTX_ATTR_PAIR(*(u16 *) (vtx + 8), *(u16 *) (vtx + 0xA), weightCount);
                    WRITE_VTX_ATTR_PAIR(*(u16 *) (vtx + 0xC), *(u16 *) (vtx + 0xE), weightCount);
                    vtx += 0x10;
                }
                GXEnd();
            }
        } else {
            u8 *arrays = w + 0x30;
            u8 stride = (u8) (weightCount * 4 + 0x14);
            u8 *header;
            u8 *vtx;
            u16 triCount, quadCount;
            s32 i;

            GXSetArray(9, arrays, stride);
            GXSetArray(0xA, arrays + 0xC, stride);
            for (i = 0; i < weightCount; i++) {
                SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0 + i, GX_INDEX16, GX_TEX_ST, GX_S16, 10);
                GXSetArray(i + 0xD, arrays + 0x14 + i * 4, stride);
            }

            FlushChannelState();
            header = arrays + stride * *(u16 *) (w + 0x1C);
            triCount = *(u16 *) (header + 0);
            quadCount = *(u16 *) (header + 2);
            vtx = header + 4;

            if ((s32) triCount > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, triCount * 3);
                for (i = 0; i < (s32) triCount; i++) {
                    WRITE_VTX_ATTR_PAIR(*(u16 *) (vtx + 0), *(u16 *) (vtx + 0), weightCount);
                    WRITE_VTX_ATTR_PAIR(*(u16 *) (vtx + 2), *(u16 *) (vtx + 2), weightCount);
                    WRITE_VTX_ATTR_PAIR(*(u16 *) (vtx + 4), *(u16 *) (vtx + 4), weightCount);
                    vtx += 6;
                }
                GXEnd();
            }

            if ((s32) quadCount > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
                for (i = 0; i < (s32) quadCount; i++) {
                    WRITE_VTX_ATTR_PAIR(*(u16 *) (vtx + 0), *(u16 *) (vtx + 0), weightCount);
                    WRITE_VTX_ATTR_PAIR(*(u16 *) (vtx + 2), *(u16 *) (vtx + 2), weightCount);
                    WRITE_VTX_ATTR_PAIR(*(u16 *) (vtx + 4), *(u16 *) (vtx + 4), weightCount);
                    WRITE_VTX_ATTR_PAIR(*(u16 *) (vtx + 6), *(u16 *) (vtx + 6), weightCount);
                    vtx += 8;
                }
                GXEnd();
            }
        }
    }
}

#undef WRITE_VTX_ATTR_PAIR
