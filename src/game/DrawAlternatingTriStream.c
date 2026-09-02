#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B80E0
 * @note Size: 0xDC
 *
 * Confirmed via ground-truth disasm (matches this translation exactly).
 * Same family as MaybeDrawTripledQuadStream and siblings
 * (game/DrawTripledQuadStream.c), but draws GX_TRIANGLES over a stream
 * of 0xC-byte records (3 u16 fields), vertex count `count * 3`,
 * writing each field an alternating 3/2/3/2/3/2 number of times. Real
 * purpose and struct/field names unconfirmed.
 */
void *MaybeDrawAlternatingTriStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, (u16) (count * 3));
    for (i = 0; i < count; i++) {
        GXWGFifo.u16 = *(u16 *) (data + 0);
        GXWGFifo.u16 = *(u16 *) (data + 0);
        GXWGFifo.u16 = *(u16 *) (data + 0);
        GXWGFifo.u16 = *(u16 *) (data + 2);
        GXWGFifo.u16 = *(u16 *) (data + 2);
        GXWGFifo.u16 = *(u16 *) (data + 4);
        GXWGFifo.u16 = *(u16 *) (data + 4);
        GXWGFifo.u16 = *(u16 *) (data + 4);
        GXWGFifo.u16 = *(u16 *) (data + 6);
        GXWGFifo.u16 = *(u16 *) (data + 6);
        GXWGFifo.u16 = *(u16 *) (data + 8);
        GXWGFifo.u16 = *(u16 *) (data + 8);
        GXWGFifo.u16 = *(u16 *) (data + 8);
        GXWGFifo.u16 = *(u16 *) (data + 0xA);
        GXWGFifo.u16 = *(u16 *) (data + 0xA);
        data += 0xC;
    }
    return data;
}
