#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B871C
 * @note Size: 0x15C
 *
 * true 100% - this is NOT manually unrolled at the source level despite
 * the "Unrolled" name (kept for continuity with the other 4 siblings
 * in this cluster): it's a plain per-record `for` loop, same shape as
 * MaybeDrawTripledQuadStream. MWCC's own -O4 auto-unroller doubles the
 * loop body and splits it into a ctr-counted main loop (2 records/
 * iteration) plus a ctr-counted remainder loop for the trailing odd
 * record - exactly the mtctr/bdnz idiom retail uses. Writing the
 * doubling out by hand (as this file previously did) defeats that
 * auto-unroller entirely: MWCC falls back to a manual addic./bne
 * decrement idiom for a hand-unrolled guarded do-while loop, no matter
 * how the C is restructured (confirmed both loop-shape and >20 minimal
 * standalone repros, incl. one with no manual unrolling at all other
 * than this exact unroll factor of 2 - MWCC's own auto-unroll pass
 * only emits the ctr idiom when it does the doubling itself). Same
 * 2/1-per-field "Descending" pattern as MaybeDrawDescendingTriStream
 * would be. Real purpose and struct/field names unconfirmed.
 * Field/attribute order (POS/NRM/CLR0/TEX0-TEX4, all GX_INDEX16)
 * confirmed via game/DrawTripledQuadStream.c's vtxfmt trace.
 */
void *MaybeDrawUnrolledDescendingTriStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, (u16) (count * 3));
    for (i = 0; i < count; i++) {
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXNormal1x16(*(u16 *) (data + 2));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 0xA));
        data += 0xC;
    }
    GXEnd();
    return data;
}
