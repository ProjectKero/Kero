#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B9668
 * @note Size: 0x15C
 *
 * true 100% - not manually unrolled at the source level despite the
 * "Unrolled" name (see game/DrawUnrolledDescendingTriStream.c for the
 * full mechanism): a plain per-record `for` loop, where MWCC's own
 * -O4 auto-unroller doubles the body into the ctr-counted main+
 * remainder loop pair retail has. Byte-identical shape to
 * MaybeDrawUnrolledTripledSmallTriStream (game/DrawUnrolledTripledSmallTriStream.c)
 * at a different address.
 * Field/attribute order (POS/NRM/CLR0/TEX0-TEX4, all GX_INDEX16)
 * confirmed via game/DrawTripledQuadStream.c's vtxfmt trace.
 */
void *MaybeDrawUnrolledTripledSmallTriStream2(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, (u16) (count * 3));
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
        data += 6;
    }
    GXEnd();
    return data;
}
