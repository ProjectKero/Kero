#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B935C
 * @note Size: 0x144
 *
 * NonMatching: real logic/control-flow 100% correct (confirmed via
 * ground-truth disasm, including the ctr-safety guard before each
 * loop). The GXBegin prologue gap other siblings in this cluster had
 * (see game/DrawTripledQuadStream.c) is fixed here too (dropping the
 * redundant `& 0xFFFC` mask on `count * 4`), but this function has a
 * SEPARATE, still-open gap: same shape as MaybeDrawUnrolledDescendingTriStream
 * (game/DrawUnrolledDescendingTriStream.c) - MWCC compiles both loops
 * with an addic./bne decrement idiom instead of retail's mtctr/bdnz,
 * not chased further. Same 4-field/8-byte record as
 * MaybeDrawQuadrupledQuadStream, each field written 2 times, but
 * manually unrolled 2 records (0x10 bytes) at a time with a leftover
 * single-record tail loop for odd counts. Real purpose and
 * struct/field names unconfirmed.
 */
void *MaybeDrawUnrolledDoubledQuadStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    u32 half;
    s32 remainder;

    GXBegin(GX_QUADS, vtxfmt, (u16) (count * 4));
    if (count > 0) {
        remainder = count;
        half = (u32) count >> 1;
        if (half != 0) {
            do {
                GXWGFifo.u16 = *(u16 *) (data + 0);
                GXWGFifo.u16 = *(u16 *) (data + 0);
                GXWGFifo.u16 = *(u16 *) (data + 2);
                GXWGFifo.u16 = *(u16 *) (data + 2);
                GXWGFifo.u16 = *(u16 *) (data + 4);
                GXWGFifo.u16 = *(u16 *) (data + 4);
                GXWGFifo.u16 = *(u16 *) (data + 6);
                GXWGFifo.u16 = *(u16 *) (data + 6);
                GXWGFifo.u16 = *(u16 *) (data + 8);
                GXWGFifo.u16 = *(u16 *) (data + 8);
                GXWGFifo.u16 = *(u16 *) (data + 0xA);
                GXWGFifo.u16 = *(u16 *) (data + 0xA);
                GXWGFifo.u16 = *(u16 *) (data + 0xC);
                GXWGFifo.u16 = *(u16 *) (data + 0xC);
                GXWGFifo.u16 = *(u16 *) (data + 0xE);
                GXWGFifo.u16 = *(u16 *) (data + 0xE);
                data += 0x10;
            } while (--half != 0);
            remainder = count & 1;
        }
        if (remainder != 0) {
            do {
                GXWGFifo.u16 = *(u16 *) (data + 0);
                GXWGFifo.u16 = *(u16 *) (data + 0);
                GXWGFifo.u16 = *(u16 *) (data + 2);
                GXWGFifo.u16 = *(u16 *) (data + 2);
                GXWGFifo.u16 = *(u16 *) (data + 4);
                GXWGFifo.u16 = *(u16 *) (data + 4);
                GXWGFifo.u16 = *(u16 *) (data + 6);
                GXWGFifo.u16 = *(u16 *) (data + 6);
                data += 8;
            } while (--remainder != 0);
        }
    }
    return data;
}
