#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B95A4
 * @note Size: 0xC4
 *
 * Confirmed via ground-truth disasm (matches this translation exactly).
 * Byte-identical shape to MaybeDrawQuadrupledTriStream (game/QuadrupledTriStream.c) at a different address - same
 * 3-field/6-byte record, each field written 4 times. Real purpose
 * and struct/field names unconfirmed.
 */
void *MaybeDrawQuadrupledTriStream2(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, (u16) (count * 3));
    for (i = 0; i < count; i++) {
        GXWGFifo.u16 = *(u16 *) (data + 0);
        GXWGFifo.u16 = *(u16 *) (data + 0);
        GXWGFifo.u16 = *(u16 *) (data + 0);
        GXWGFifo.u16 = *(u16 *) (data + 0);
        GXWGFifo.u16 = *(u16 *) (data + 2);
        GXWGFifo.u16 = *(u16 *) (data + 2);
        GXWGFifo.u16 = *(u16 *) (data + 2);
        GXWGFifo.u16 = *(u16 *) (data + 2);
        GXWGFifo.u16 = *(u16 *) (data + 4);
        GXWGFifo.u16 = *(u16 *) (data + 4);
        GXWGFifo.u16 = *(u16 *) (data + 4);
        GXWGFifo.u16 = *(u16 *) (data + 4);
        data += 6;
    }
    return data;
}
