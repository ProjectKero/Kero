#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B871C
 * @note Size: 0x15C
 *
 * NonMatching: real logic/control-flow 100% correct (confirmed via
 * ground-truth disasm, including the ctr-safety guard before each loop
 * - real PPC bdnz wraps to 0xFFFFFFFF on a zero count, so both loops
 * are guarded by an explicit != 0 check). Retail compiles both loops
 * using mtctr/bdnz; this source instead makes MWCC choose an
 * addic./bne decrement-count idiom for both - same semantics, +12
 * bytes, not chased further (a `for` loop rewrite made it far worse,
 * not better). Same 2/1-per-field "Descending" pattern as MaybeDrawDescendingTriStream
 * would be, but manually unrolled 2 triangles (0x18 bytes) at a time,
 * with a single leftover triangle (0xC bytes) handled after if `count`
 * is odd. Real purpose and struct/field names unconfirmed.
 */
void *MaybeDrawUnrolledDescendingTriStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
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
                GXWGFifo.u16 = *(u16 *) (data + 2);
                GXWGFifo.u16 = *(u16 *) (data + 4);
                GXWGFifo.u16 = *(u16 *) (data + 4);
                GXWGFifo.u16 = *(u16 *) (data + 6);
                GXWGFifo.u16 = *(u16 *) (data + 8);
                GXWGFifo.u16 = *(u16 *) (data + 8);
                GXWGFifo.u16 = *(u16 *) (data + 0xA);
                GXWGFifo.u16 = *(u16 *) (data + 0xC);
                GXWGFifo.u16 = *(u16 *) (data + 0xC);
                GXWGFifo.u16 = *(u16 *) (data + 0xE);
                GXWGFifo.u16 = *(u16 *) (data + 0x10);
                GXWGFifo.u16 = *(u16 *) (data + 0x10);
                GXWGFifo.u16 = *(u16 *) (data + 0x12);
                GXWGFifo.u16 = *(u16 *) (data + 0x14);
                GXWGFifo.u16 = *(u16 *) (data + 0x14);
                GXWGFifo.u16 = *(u16 *) (data + 0x16);
                data += 0x18;
            } while (--half != 0);
            remainder = count & 1;
        }
        if (remainder != 0) {
            do {
                GXWGFifo.u16 = *(u16 *) (data + 0);
                GXWGFifo.u16 = *(u16 *) (data + 0);
                GXWGFifo.u16 = *(u16 *) (data + 2);
                GXWGFifo.u16 = *(u16 *) (data + 4);
                GXWGFifo.u16 = *(u16 *) (data + 4);
                GXWGFifo.u16 = *(u16 *) (data + 6);
                GXWGFifo.u16 = *(u16 *) (data + 8);
                GXWGFifo.u16 = *(u16 *) (data + 8);
                GXWGFifo.u16 = *(u16 *) (data + 0xA);
                data += 0xC;
            } while (--remainder != 0);
        }
    }
    return data;
}
