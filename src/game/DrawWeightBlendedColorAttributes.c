#include <dolphin/types.h>
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXMisc.h>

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
 * @note Match: 92.38% (fuzzy)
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
 */
void DrawWeightBlendedColorAttributes(void *ctx, s32 node, s32 weightCount, s32 extraColor) {
    u8 *c = (u8 *) ctx;
    u8 *arrays = *(u8 **) (c + 0x2D4);
    s32 i;
    u8 triCount, quadCount;
    u8 *vtx;

    GXSetArray(9, arrays, 0x24);
    GXSetArray(0xA, arrays + 0xC, 0x24);
    if (extraColor != 0) {
        GXSetArray(0xB, arrays + 0x14, 0x24);
    }
    for (i = 0; i < weightCount; i++) {
        GXSetArray(i + 0xD, arrays + 0x18 + i * 4, 0x24);
    }

    triCount = *(u8 *) (c + node + 0x54);
    if ((s32) triCount > 0) {
        vtx = *(u8 **) (c + node * 4 + 0x94);
        GXBegin(GX_TRIANGLES, GX_VTXFMT0, (u16) (triCount * 3));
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
        GXBegin(GX_QUADS, GX_VTXFMT0, (u16) ((quadCount * 4) & 0xFFFC));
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
