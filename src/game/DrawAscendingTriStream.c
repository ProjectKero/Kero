#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B857C
 * @note Size: 0xDC
 *
 * Confirmed via ground-truth disasm (matches this translation exactly).
 * GX_TRIANGLES sibling of MaybeDrawAscendingQuadStream
 * (game/DrawAscendingQuadStream.c): writes each of the 6 u16 fields of
 * a 0xC-byte record an alternating 2/3/2/3/2/3 number of times. Real
 * purpose and struct/field names unconfirmed.
 */
void *MaybeDrawAscendingTriStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, (u16) (count * 3));
    for (i = 0; i < count; i++) {
        GXWGFifo.u16 = *(u16 *) (data + 0);
        GXWGFifo.u16 = *(u16 *) (data + 0);
        GXWGFifo.u16 = *(u16 *) (data + 2);
        GXWGFifo.u16 = *(u16 *) (data + 2);
        GXWGFifo.u16 = *(u16 *) (data + 2);
        GXWGFifo.u16 = *(u16 *) (data + 4);
        GXWGFifo.u16 = *(u16 *) (data + 4);
        GXWGFifo.u16 = *(u16 *) (data + 6);
        GXWGFifo.u16 = *(u16 *) (data + 6);
        GXWGFifo.u16 = *(u16 *) (data + 6);
        GXWGFifo.u16 = *(u16 *) (data + 8);
        GXWGFifo.u16 = *(u16 *) (data + 8);
        GXWGFifo.u16 = *(u16 *) (data + 0xA);
        GXWGFifo.u16 = *(u16 *) (data + 0xA);
        GXWGFifo.u16 = *(u16 *) (data + 0xA);
        data += 0xC;
    }
    return data;
}
