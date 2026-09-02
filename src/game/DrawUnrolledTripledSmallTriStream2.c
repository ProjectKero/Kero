#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B9668
 * @note Size: 0x15C
 *
 * NonMatching: real logic/control-flow 100% correct (confirmed via
 * ground-truth disasm). Byte-identical shape to
 * MaybeDrawUnrolledTripledSmallTriStream (game/DrawUnrolledTripledSmallTriStream.c)
 * at a different address - same addic-vs-ctr codegen gap, not chased.
 */
void *MaybeDrawUnrolledTripledSmallTriStream2(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    u32 half;
    s32 remainder;

    GXBegin(GX_TRIANGLES, vtxfmt, (u16) (count * 3));
    if (count > 0) {
        remainder = count;
        half = (u32) count >> 1;
        if (half != 0) {
            do {
                GXWGFifo.u16 = *(u16 *) (data + 0);
                GXWGFifo.u16 = *(u16 *) (data + 0);
                GXWGFifo.u16 = *(u16 *) (data + 0);
                GXWGFifo.u16 = *(u16 *) (data + 2);
                GXWGFifo.u16 = *(u16 *) (data + 2);
                GXWGFifo.u16 = *(u16 *) (data + 2);
                GXWGFifo.u16 = *(u16 *) (data + 4);
                GXWGFifo.u16 = *(u16 *) (data + 4);
                GXWGFifo.u16 = *(u16 *) (data + 4);
                GXWGFifo.u16 = *(u16 *) (data + 6);
                GXWGFifo.u16 = *(u16 *) (data + 6);
                GXWGFifo.u16 = *(u16 *) (data + 6);
                GXWGFifo.u16 = *(u16 *) (data + 8);
                GXWGFifo.u16 = *(u16 *) (data + 8);
                GXWGFifo.u16 = *(u16 *) (data + 8);
                GXWGFifo.u16 = *(u16 *) (data + 0xA);
                GXWGFifo.u16 = *(u16 *) (data + 0xA);
                GXWGFifo.u16 = *(u16 *) (data + 0xA);
                data += 0xC;
            } while (--half != 0);
            remainder = count & 1;
        }
        if (remainder != 0) {
            do {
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
            } while (--remainder != 0);
        }
    }
    return data;
}
