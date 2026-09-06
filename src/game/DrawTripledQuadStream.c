#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B7CB8
 * @note Size: 0x124
 *
 * true 100% - the `& 0xFFFC` mask on `count * 4` was a red herring:
 * mathematically redundant (a multiple of 4 already has its low 2 bits
 * clear) but its mere presence in the expression tree perturbed
 * MWCC's call-argument scheduler enough to swap GXBegin's constant/
 * parameter register roles versus retail (found via decomp-permuter).
 * Begins a GX_QUADS draw of `count * 4` vertices in `vtxfmt`, then for
 * each of `count` 0x10-byte source records writes 8 indexed vertex
 * attributes (POS, NRM, CLR0, TEX0-TEX4) to the GX FIFO 3 times in a
 * row each before advancing to the next record. Returns the advanced
 * source pointer. This function itself has no direct `bl` callers -
 * it's only reachable via the shared per-type callback table at
 * lbl_8024FF60 (0x8024FF60-0x8024FFF0, 36 function-pointer slots) -
 * see game/ReturnThirdArg.c for that table's default-slot sibling.
 *
 * Field/attribute order derivation (fully traced, not guessed):
 * 1. One dispatch path into this table is the function at 0x80059f58
 *    (not yet independently decompiled/named), which at ~0x8005a148
 *    does `lwzx r12, r6, r0` with r6 = lbl_8024FF60-relative and
 *    `r0 = (mulli(r31,9) + r30 + 0x12) << 2` - this indexing CAN reach
 *    this function's own slot (0x8024FFD8, i.e. table offset 0x78 =
 *    30 words = index 30, solvable as r31=2,r30=0 or similar). The
 *    vtxfmt argument (r3) at this bctrl is a hardcoded `li r3, 0`
 *    (GX_VTXFMT0) - true for every slot this call site can reach.
 * 2. That SAME function (0x80059f58) reconfigures GX_VTXFMT0 itself,
 *    immediately before the dispatch loop, via repeated calls to a
 *    cached-attribute-setter helper at 0x80130504 (params: fmt, attr,
 *    GXAttrType-for-GXSetVtxDesc, compCnt, compType, frac - it also
 *    lazily calls the real GXSetVtxDesc-equivalent bit-set and skips
 *    redundant work via a per-format cache, `beqlr` if unchanged):
 *      GX_VA_POS  (attr 9):  GX_INDEX16, GX_POS_XYZ,  GX_F32
 *      GX_VA_NRM  (attr 10): GX_INDEX16, GX_NRM_XYZ,  GX_S16
 *      GX_VA_CLR0 (attr 11): GX_INDEX16, GX_CLR_RGBA, GX_RGBA8  (only if a flag bit is set - see the setup function's own r31 check)
 *      GX_VA_TEX0..TEX(r30-1): GX_INDEX16, GX_TEX_ST, GX_S16, frac 10 - looped r30 times (r30 is a runtime count, read from the calling context, not a compile-time constant)
 * 3. GX vertex data is written in a FIXED order per the GX_VA_* enum
 *    (POS < NRM < CLR0 < CLR1 < TEX0 < TEX1 < ...) regardless of the
 *    order GXSetVtxAttrFmt was called in - so this function's 8
 *    fields, in FIFO-write order, are POS, NRM, CLR0, TEX0, TEX1,
 *    TEX2, TEX3, TEX4 (i.e. r30=5 texcoords was active at this
 *    dispatch site). Every other function in this cluster shares the
 *    same attribute ORDER (POS, NRM, CLR0, TEX0, TEX1, ...) - only the
 *    total field COUNT differs (matching however many were active at
 *    THAT function's own dispatch site), which is how the "why 4
 *    fields here but 8 there" siblings were disambiguated.
 * 4. A DIFFERENT, unrelated caller of GXSetVtxAttrFmt for GX_VTXFMT0
 *    (0x80033380) configures POS as GX_DIRECT (not indexed) - proof
 *    GX_VTXFMT0 is a shared, dynamically-reconfigured hardware slot,
 *    reused for a totally different vertex layout elsewhere in the
 *    frame. Do NOT treat any single GXSetVtxAttrFmt caller as "the"
 *    config without also confirming it's on the path to the specific
 *    dispatch site in question (this file's confirmation used the
 *    0x80059f58 path specifically, because THAT function is the one
 *    that both configures the format AND performs the dispatch that
 *    can reach this slot).
 *
 * Real purpose (likely triple-vertex point-sprite expansion - though
 * writing 3 IDENTICAL indices per attribute doesn't obviously explain
 * how GX_QUADS' 4th vertex gets distinct data, and 8 fields x 3 reps =
 * 24 values but GXBegin declares count*4 vertices at 8 attrs/vertex =
 * 32 expected values per record, a real unresolved discrepancy - so
 * this purpose guess is NOT baked into the function name) and struct
 * field names remain unconfirmed. Part of the same per-type callback
 * table as MaybeReturnThirdArg's cluster.
 */
void *MaybeDrawTripledQuadStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, (u16) (count * 4));
    for (i = 0; i < count; i++) {
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 0xA));
        GXTexCoord1x16(*(u16 *) (data + 0xA));
        GXTexCoord1x16(*(u16 *) (data + 0xA));
        GXTexCoord1x16(*(u16 *) (data + 0xC));
        GXTexCoord1x16(*(u16 *) (data + 0xC));
        GXTexCoord1x16(*(u16 *) (data + 0xC));
        GXTexCoord1x16(*(u16 *) (data + 0xE));
        GXTexCoord1x16(*(u16 *) (data + 0xE));
        GXTexCoord1x16(*(u16 *) (data + 0xE));
        data += 0x10;
    }
    GXEnd();
    return data;
}
