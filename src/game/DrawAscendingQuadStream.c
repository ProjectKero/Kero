#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B82A8
 * @note Size: 0x104
 *
 * NonMatching: same reproducible 6-instruction GXBegin-arg-staging
 * prologue gap as MaybeDrawTripledQuadStream and siblings (confirmed
 * via ground-truth disasm - loop body is byte-identical, not chased
 * further). Same family as MaybeDrawTripledQuadStream
 * (game/DrawTripledQuadStream.c), but writes each of the 8 u16 fields
 * an alternating 2/3/2/3/2/3/2/3 number of times. Real purpose and
 * struct/field names unconfirmed.
 */
void *MaybeDrawAscendingQuadStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, (u16) ((count * 4) & 0xFFFC));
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
        GXWGFifo.u16 = *(u16 *) (data + 0xC);
        GXWGFifo.u16 = *(u16 *) (data + 0xC);
        GXWGFifo.u16 = *(u16 *) (data + 0xE);
        GXWGFifo.u16 = *(u16 *) (data + 0xE);
        GXWGFifo.u16 = *(u16 *) (data + 0xE);
        data += 0x10;
    }
    return data;
}
