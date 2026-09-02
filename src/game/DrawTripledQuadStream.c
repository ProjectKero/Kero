#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B7CB8
 * @note Size: 0x124
 *
 * true 100% - the `& 0xFFFC` mask on `count * 4` was a red herring:
 * mathematically redundant (a multiple of 4 already has its low 2 bits
 * clear) but its mere presence in the expression tree perturbed
 * MWCC's call-argument scheduler enough to swap GXBegin's constant/
 * parameter register roles versus retail (found via decomp-permuter).
 * Begins a GX_QUADS draw of `count * 4` vertices in `vtxfmt`, then
 * for each of `count` 0x10-byte source records writes each of its 8
 * u16 fields to the GX FIFO 3 times in a row before advancing to the
 * next record. Returns the advanced source pointer. Real purpose
 * (likely triple-vertex point-sprite expansion, part of the same
 * per-type callback table as MaybeReturnThirdArg's cluster) and
 * struct/field names unconfirmed.
 */
void *MaybeDrawTripledQuadStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, (u16) (count * 4));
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
        GXWGFifo.u16 = *(u16 *) (data + 6);
        GXWGFifo.u16 = *(u16 *) (data + 6);
        GXWGFifo.u16 = *(u16 *) (data + 6);
        GXWGFifo.u16 = *(u16 *) (data + 8);
        GXWGFifo.u16 = *(u16 *) (data + 8);
        GXWGFifo.u16 = *(u16 *) (data + 8);
        GXWGFifo.u16 = *(u16 *) (data + 0xA);
        GXWGFifo.u16 = *(u16 *) (data + 0xA);
        GXWGFifo.u16 = *(u16 *) (data + 0xA);
        GXWGFifo.u16 = *(u16 *) (data + 0xC);
        GXWGFifo.u16 = *(u16 *) (data + 0xC);
        GXWGFifo.u16 = *(u16 *) (data + 0xC);
        GXWGFifo.u16 = *(u16 *) (data + 0xE);
        GXWGFifo.u16 = *(u16 *) (data + 0xE);
        GXWGFifo.u16 = *(u16 *) (data + 0xE);
        data += 0x10;
    }
    return data;
}
