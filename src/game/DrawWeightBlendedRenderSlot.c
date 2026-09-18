#include <dolphin/types.h>
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXMisc.h>
#include "game/RenderSlotFlags.h"
#include "game/Message.h"
#include "game/TevStageSetters.h"
#include "game/SetChannelMtx.h"
#include "game/DrawEngineFlush.h"

extern u8 lbl_8029A810[0x1420]; /* MessageChannelParams - shared message/UI GX-state blob, see game/MessageChannelParams.c's own extern comment */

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
 * @note Match: 91.17% (fuzzy)
 *
 * Real slot pointer `slot = *(void **) (ctx + 0x74)` (same ctx+0x74
 * pattern as game/RenderSlotMotion.c/game/RenderSlotFlags.c). Binds a
 * texture: if `slot->4 != 1`, or `slot->4 == 1` and `slot->8` (s16) is
 * -1, binds `widget->0xE`; otherwise binds `(s32) slot->8` itself (real
 * disasm - the compare value stays live in the argument register, not a
 * re-read of `widget->0xE`). If `ctx->0x78` is a null function pointer,
 * or that callback (called as `cb(ctx, widget)`) returns nonzero: when
 * `slot->4 == 1`, sets bit 0x1 of `lbl_8029A810+0x6EB` (see
 * game/fn_80007700.c's identical statement), installs `slot+0x50` as
 * channel 6's matrix via `SetChannelMtx(6, slot+0x50)` (the 3rd register
 * m2c's own first cut treated as an argument here is `&lbl_8029A810`,
 * a leftover live value from the immediately preceding statement, not a
 * real 3rd argument - SetChannelMtx only takes 2), and sets up texcoord
 * gen 0/tev order/tex-order-count for a single texture stage.
 *
 * Then, if `widget->0x2D` (a per-vertex weight/matrix-index count,
 * 0-8) is positive and `widget->0xC` has bit 0x80 set: uses a fixed
 * 0x14-byte vertex stride, registers 2 GXSetArray weight-index arrays
 * (GX_ARRAY 9/0xA) plus one more per weight (0xD..0xD+count-1, each a
 * `count`-byte-stride array over the SAME weight-index column),
 * configuring a TEV stage per weight via MaybeSetTevStageParam. Reads a
 * `{u16 triCount; u16 quadCount;}` record immediately after the arrays,
 * then walks `triCount` 0xC-byte vertex records (3 attribute pairs -
 * fields 0/2, 4/6, 8/A, each written as WRITE_VTX_ATTR_PAIR) inside a
 * GX_TRIANGLES batch, then `quadCount` 0x10-byte records (4 attribute
 * pairs - 0/2, 4/6, 8/A, C/E) inside a GX_QUADS batch.
 *
 * If that same top-level condition is false instead: uses a computed
 * byte stride (`count*4+0x14`, saturated to a u8 for GXSetArray) over
 * the same array layout, then the SAME triCount/GX_TRIANGLES (3-pair,
 * 0xC-byte-stride) then quadCount/GX_QUADS (3-pair, not 4 - real
 * disasm advances the quad vertex pointer by only 8 bytes here, not
 * 0x10) walk as above.
 *
 * Confirmed via full ground-truth disasm - every field offset, call
 * argument and loop shape checked directly against
 * build/GKREB2/asm/auto_01_8005435C_text.s. NonMatching: real field/
 * struct names beyond the confirmed offsets are unconfirmed, and the
 * many spill/reload round-trips through this many inlined vertex writes
 * are not expected to land register-exact on a first pass.
 */
void DrawWeightBlendedRenderSlot(void *ctx, void *widget) {
    u8 *slot = *(u8 **) ((u8 *) ctx + 0x74);
    u8 *w = (u8 *) widget;
    s32 (*cb)(void *, void *) = *(s32 (**)(void *, void *)) ((u8 *) ctx + 0x78);
    s32 weightCount;

    if (*(s32 *) (slot + 4) != 1) {
        BindTextTexture(*(u16 *) (w + 0xE));
    } else {
        s16 texId = *(s16 *) (slot + 8);
        if (texId == -1) {
            BindTextTexture(*(u16 *) (w + 0xE));
        } else {
            BindTextTexture(texId);
        }
    }

    if (cb == NULL || cb(ctx, widget) != 0) {
        if (*(s32 *) (slot + 4) == 1) {
            lbl_8029A810[0x6EB] = lbl_8029A810[0x6EB] | 1;
            SetChannelMtx(6, (f32 (*)[4]) (slot + 0x50));
            DisableTexCoordGen(0, 0, 4, 0x1E);
            SetTevOrder(0, 0, 0, 4);
            SetTexCoordGenCount(1);
        }

        MaybeResetTevStage(0);
        MaybeSetTevStageParam(0, 9, 3, 1, 4, 0);
        MaybeSetTevStageParam(0, 0xA, 3, 0, 3, 0);

        weightCount = *(u8 *) (w + 0x2D);
        if (weightCount > 0 && (*(u16 *) (w + 0xC) & 0x80)) {
            u8 *arrays = w + 0x30;
            u8 *header = arrays + *(u16 *) (w + 0x1C) * 0x14;
            u8 *vtx;
            u16 triCount, quadCount;
            s32 i;

            GXSetArray(9, arrays, 0x14);
            GXSetArray(0xA, arrays + 0xC, 0x14);
            for (i = 0; i < weightCount; i++) {
                MaybeSetTevStageParam(0, i + 0xD, 3, 1, 3, 0xA);
                GXSetArray(i + 0xD, arrays + i * 4, (u8) (weightCount * 4));
            }

            MaybeFlushChannelState();
            triCount = *(u16 *) (header + 0);
            quadCount = *(u16 *) (header + 2);
            vtx = header + 4;

            if ((s32) triCount > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, (u16) (triCount * 3));
                for (i = 0; i < (s32) triCount; i++) {
                    WRITE_VTX_ATTR_PAIR(*(u16 *) (vtx + 0), *(u16 *) (vtx + 2), weightCount);
                    WRITE_VTX_ATTR_PAIR(*(u16 *) (vtx + 4), *(u16 *) (vtx + 6), weightCount);
                    WRITE_VTX_ATTR_PAIR(*(u16 *) (vtx + 8), *(u16 *) (vtx + 0xA), weightCount);
                    vtx += 0xC;
                }
                GXEnd();
            }

            if ((s32) quadCount > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, (u16) ((quadCount * 4) & 0xFFFC));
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
                MaybeSetTevStageParam(0, i + 0xD, 3, 1, 3, 0xA);
                GXSetArray(i + 0xD, arrays + 0x14 + i * 4, stride);
            }

            MaybeFlushChannelState();
            header = arrays + stride * *(u16 *) (w + 0x1C);
            triCount = *(u16 *) (header + 0);
            quadCount = *(u16 *) (header + 2);
            vtx = header + 4;

            if ((s32) triCount > 0) {
                GXBegin(GX_TRIANGLES, GX_VTXFMT0, (u16) (triCount * 3));
                for (i = 0; i < (s32) triCount; i++) {
                    WRITE_VTX_ATTR_PAIR(*(u16 *) (vtx + 0), *(u16 *) (vtx + 0), weightCount);
                    WRITE_VTX_ATTR_PAIR(*(u16 *) (vtx + 2), *(u16 *) (vtx + 2), weightCount);
                    WRITE_VTX_ATTR_PAIR(*(u16 *) (vtx + 4), *(u16 *) (vtx + 4), weightCount);
                    vtx += 6;
                }
                GXEnd();
            }

            if ((s32) quadCount > 0) {
                GXBegin(GX_QUADS, GX_VTXFMT0, (u16) ((quadCount * 4) & 0xFFFC));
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
