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
 */
void *MaybeDrawUnrolledTripledSmallTriStream2(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, (u16) (count * 3));
    for (i = 0; i < count; i++) {
        GXWGFifo.u16 = *(u16 *) (data + 0);
        GXWGFifo.u16 = *(u16 *) (data + 0);
        GXWGFifo.u16 = *(u16 *) (data + 0);
        GXWGFifo.u16 = *(u16 *) (data + 2);
        GXWGFifo.u16 = *(u16 *) (data + 2);
        GXWGFifo.u16 = *(u16 *) (data + 2);
        GXWGFifo.u16 = *(u16 *) (data + 4);
        GXWGFifo.u16 = *(u16 *) (data + 4);
        GXWGFifo.u16 = *(u16 *) (data + 4);
        data += 6;
    }
    return data;
}
