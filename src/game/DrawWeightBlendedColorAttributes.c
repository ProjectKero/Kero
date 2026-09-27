#include <dolphin/types.h>
#include <dolphin/gx.h>
#include <dolphin/gx.h>

/* Writes one WGPIPE (0xCC008000) u8 vertex-color attribute value `fixed`
 * times, then `count` more times - the exact real shape MWCC generated
 * (and unrolls by 8, with a scalar remainder loop, at -O4) for every one
 * of the color-attribute writes below. Kept as a macro (per
 * kero_m2c_playbook's "post-landing cleanup" note) so each call site gets
 * its own literal inline expansion, matching retail's real per-site
 * duplication instead of a shared-callee shape. `fixed` (2 or 3) is
 * itself real branch-duplicated retail structure (arg3 selects a whole
 * separate code path, confirmed via disasm), not folded into a runtime
 * parameter. */
#define WRITE_VTX_BYTE(val, fixed, count)                    \
    do {                                                      \
        s32 _i;                                               \
        for (_i = 0; _i < (fixed); _i++) {                      \
            *(u8 *) 0xCC008000 = (val);                          \
        }                                                      \
        for (_i = 0; _i < (s32) (count); _i++) {                \
            *(u8 *) 0xCC008000 = (val);                          \
        }                                                      \
    } while (0)

/**
 * @note Address: 0x800A63DC
 * @note Size: 0xB2C
 * @note Match: 93.59% (fuzzy)
 *
 * Registers `weightCount` (arg2) weight-index arrays (GX_ARRAY 9/0xA,
 * plus 0xB when `extraColor` (arg3) is set) over `ctx->0x2D4`'s own
 * 0x24-byte-stride sub-arrays (fixed slots at +0/+0xC/+0x14, then one
 * more per weight at +0x18+i*4), then draws 2 vertex batches straight to
 * the WGPIPE: `ctx[node]->0x54` (u8) triangles using vertex records at
 * `ctx[node*4]->0x94` (0xC-byte stride, 3 u8 color fields), then
 * `ctx[node]->0x194` (u8) quads using records at `ctx[node*4]->0x1D4`
 * (0x10-byte stride, 4 u8 color fields). Each color field is written
 * `WRITE_VTX_BYTE`'s own real "2 or 3 fixed copies + weightCount more"
 * shape - `extraColor` selects the whole 2-vs-3-fixed-copy code path via
 * real disasm branch duplication, not a runtime-parameterized count.
 *
 * Confirmed via full ground-truth disasm - every field offset and loop
 * shape checked directly against
 * build/GKREB2/asm/auto_01_800A63DC_text.s. NonMatching: real field/
 * struct names beyond the confirmed offsets are unconfirmed, and the
 * many spill/reload round-trips through this many inlined vertex writes
 * are not expected to land register-exact on a first pass.
 *
 * 92.38% -> 93.59%: the `arrays = *(u8**)(c+0x2D4)` cache at the top
 * was a real bug, not just a style choice - retail re-reads `c->0x2D4`
 * fresh at each of its 4 uses (GXSetArray x3 plus the weight-array
 * loop), never caching it in a register across the intervening
 * GXSetArray calls. Inlined the read at each site instead. Remaining
 * ~474/721 word diffs are a real, not-yet-closed register-pressure gap
 * (this function needs 7 non-volatile registers, r25-r31, where retail
 * needs only 6, r26-r31 - `weightCount` lands in r31 here instead of
 * retail's sequential r28) - tried merging triCount/quadCount into one
 * shared local (regressed, reverted), not chased further this pass.
 */
void DrawWeightBlendedColorAttributes(void *ctx, s32 node, s32 weightCount, s32 extraColor) {
    u8 *c = (u8 *) ctx;
    s32 i;
    u8 triCount, quadCount;
    u8 *vtx;

    GXSetArray(9, *(u8 **) (c + 0x2D4), 0x24);
    GXSetArray(0xA, *(u8 **) (c + 0x2D4) + 0xC, 0x24);
    if (extraColor != 0) {
        GXSetArray(0xB, *(u8 **) (c + 0x2D4) + 0x14, 0x24);
    }
    for (i = 0; i < weightCount; i++) {
        GXSetArray(i + 0xD, *(u8 **) (c + 0x2D4) + 0x18 + i * 4, 0x24);
    }

    triCount = *(u8 *) (c + node + 0x54);
    if ((s32) triCount > 0) {
        vtx = *(u8 **) (c + node * 4 + 0x94);
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, triCount * 3);
        if (extraColor != 0) {
            for (i = 0; i < (s32) triCount; i++) {
                WRITE_VTX_BYTE(*(u8 *) (vtx + 0), 3, weightCount);
                WRITE_VTX_BYTE(*(u8 *) (vtx + 1), 3, weightCount);
                WRITE_VTX_BYTE(*(u8 *) (vtx + 2), 3, weightCount);
                vtx += 4;
            }
        } else {
            for (i = 0; i < (s32) triCount; i++) {
                WRITE_VTX_BYTE(*(u8 *) (vtx + 0), 2, weightCount);
                WRITE_VTX_BYTE(*(u8 *) (vtx + 1), 2, weightCount);
                WRITE_VTX_BYTE(*(u8 *) (vtx + 2), 2, weightCount);
                vtx += 4;
            }
        }
        GXEnd();
    }

    quadCount = *(u8 *) (c + node + 0x194);
    if ((s32) quadCount > 0) {
        vtx = *(u8 **) (c + node * 4 + 0x1D4);
        GXBegin(GX_QUADS, GX_VTXFMT0, quadCount * 4);
        if (extraColor != 0) {
            for (i = 0; i < (s32) quadCount; i++) {
                WRITE_VTX_BYTE(*(u8 *) (vtx + 0), 3, weightCount);
                WRITE_VTX_BYTE(*(u8 *) (vtx + 1), 3, weightCount);
                WRITE_VTX_BYTE(*(u8 *) (vtx + 2), 3, weightCount);
                WRITE_VTX_BYTE(*(u8 *) (vtx + 3), 3, weightCount);
                vtx += 4;
            }
            GXEnd();
        } else {
            for (i = 0; i < (s32) quadCount; i++) {
                WRITE_VTX_BYTE(*(u8 *) (vtx + 0), 2, weightCount);
                WRITE_VTX_BYTE(*(u8 *) (vtx + 1), 2, weightCount);
                WRITE_VTX_BYTE(*(u8 *) (vtx + 2), 2, weightCount);
                WRITE_VTX_BYTE(*(u8 *) (vtx + 3), 2, weightCount);
                vtx += 4;
            }
            GXEnd();
        }
    }
}

#undef WRITE_VTX_BYTE
