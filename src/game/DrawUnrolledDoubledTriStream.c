#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B97C4
 * @note Size: 0x114
 *
 * true 100% - not manually unrolled at the source level despite the
 * "Unrolled" name (see game/DrawUnrolledDescendingTriStream.c for the
 * base mechanism, and game/DrawUnrolledDoubledQuadStream.c for the
 * small-body auto-unroll-factor gotcha): a plain per-record `for`
 * loop, where MWCC's own -O4 auto-unroller doubles the body into the
 * ctr-counted main+remainder loop pair retail has. This record's
 * natural 6-write body needed two perturbations (found via decomp-
 * permuter) to flip the unroller's chosen factor from 8 to the
 * correct 2: hoisting the middle field's address into `tmp` (reused
 * for both of its writes) AND re-reading the loop index through a
 * pointer inside the loop condition (`*(ip = &i) < count`) - forcing
 * `i` to look address-taken changes the unroller's internal cost
 * count too. Both are otherwise-inert; only their side effect on the
 * heuristic matters. GX_TRIANGLES sibling of
 * MaybeDrawUnrolledDoubledQuadStream - the 3-field/6-byte record's
 * own "Doubled" (2x) pattern. Real purpose and struct/field names
 * unconfirmed.
 * Field/attribute order (POS/NRM/CLR0/TEX0-TEX4, all GX_INDEX16)
 * confirmed via game/DrawTripledQuadStream.c's vtxfmt trace.
 */
void *MaybeDrawUnrolledDoubledTriStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 *ip;
    u16 *tmp;
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, (u16) (count * 3));
    for (i = 0; *(ip = &i) < count; i++) {
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        tmp = (u16 *) (data + 2);
        GXNormal1x16(*tmp);
        GXNormal1x16(*tmp);
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        data += 6;
    }
    GXEnd();
    return data;
}
