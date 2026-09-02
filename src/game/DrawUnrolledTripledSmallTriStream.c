#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B8F2C
 * @note Size: 0x15C
 *
 * NonMatching: real logic/control-flow 100% correct (confirmed via
 * ground-truth disasm, including the ctr-safety guard before each
 * loop). Same shape as MaybeDrawUnrolledDescendingTriStream
 * (game/DrawUnrolledDescendingTriStream.c) - MWCC compiles both loops
 * with an addic./bne decrement idiom instead of retail's mtctr/bdnz
 * (+12 bytes), not chased further (see that file's own comment for
 * why a `for`-loop rewrite isn't worth retrying). Same 3-field/6-byte
 * "Tripled" pattern as MaybeDrawQuadrupledTriStream's siblings, but
 * manually unrolled 2 triangles at a time with a leftover single-
 * triangle tail loop for odd counts. Real purpose and struct/field
 * names unconfirmed.
 */
void *MaybeDrawUnrolledTripledSmallTriStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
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
