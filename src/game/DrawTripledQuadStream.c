#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B7CB8
 * @note Size: 0x124
 *
 * NonMatching: the 0xF8-byte loop body is byte-identical to retail
 * (every relocation and instruction matches); only the 6-instruction
 * prologue that stages GXBegin's 3 args differs in scheduling order
 * (which register holds `count` when nverts is computed) - a tie-break
 * not chased further. Begins a GX_QUADS draw of `(count * 4) & 0xFFFC`
 * vertices in `vtxfmt`, then
 * for each of `count` 0x10-byte source records writes each of its 8
 * u16 fields to the GX FIFO 3 times in a row before advancing to the
 * next record. Returns the advanced source pointer. Real purpose
 * (likely triple-vertex point-sprite expansion, part of the same
 * per-type callback table as MaybeReturnThirdArg's cluster) and
 * struct/field names unconfirmed.
 */
void *MaybeDrawTripledQuadStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, (u16) ((count * 4) & 0xFFFC));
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
