#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B88A0
 * @note Size: 0x124
 *
 * NonMatching: same reproducible 6-instruction GXBegin-arg-staging
 * prologue gap as MaybeDrawTripledQuadStream and siblings (loop body
 * byte-identical, confirmed via ground-truth disasm, not chased
 * further). New record shape for the per-type callback table: only 4
 * u16 fields per 8-byte record (vs the 8-field/0x10-byte records seen
 * elsewhere), each written 6 times. Real purpose and struct/field
 * names unconfirmed.
 */
void *MaybeDrawSextupledQuadStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, (u16) ((count * 4) & 0xFFFC));
    for (i = 0; i < count; i++) {
        GXWGFifo.u16 = *(u16 *) (data + 0);
        GXWGFifo.u16 = *(u16 *) (data + 0);
        GXWGFifo.u16 = *(u16 *) (data + 0);
        GXWGFifo.u16 = *(u16 *) (data + 0);
        GXWGFifo.u16 = *(u16 *) (data + 0);
        GXWGFifo.u16 = *(u16 *) (data + 0);
        GXWGFifo.u16 = *(u16 *) (data + 2);
        GXWGFifo.u16 = *(u16 *) (data + 2);
        GXWGFifo.u16 = *(u16 *) (data + 2);
        GXWGFifo.u16 = *(u16 *) (data + 2);
        GXWGFifo.u16 = *(u16 *) (data + 2);
        GXWGFifo.u16 = *(u16 *) (data + 2);
        GXWGFifo.u16 = *(u16 *) (data + 4);
        GXWGFifo.u16 = *(u16 *) (data + 4);
        GXWGFifo.u16 = *(u16 *) (data + 4);
        GXWGFifo.u16 = *(u16 *) (data + 4);
        GXWGFifo.u16 = *(u16 *) (data + 4);
        GXWGFifo.u16 = *(u16 *) (data + 4);
        GXWGFifo.u16 = *(u16 *) (data + 6);
        GXWGFifo.u16 = *(u16 *) (data + 6);
        GXWGFifo.u16 = *(u16 *) (data + 6);
        GXWGFifo.u16 = *(u16 *) (data + 6);
        GXWGFifo.u16 = *(u16 *) (data + 6);
        GXWGFifo.u16 = *(u16 *) (data + 6);
        data += 8;
    }
    return data;
}
