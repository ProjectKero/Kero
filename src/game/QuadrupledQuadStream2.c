#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B91B4
 * @note Size: 0xE4
 *
 * NonMatching: same reproducible GXBegin-arg-staging prologue gap as
 * MaybeDrawTripledQuadStream and siblings (loop body byte-identical,
 * confirmed via ground-truth disasm, not chased further). Byte-
 * identical shape to MaybeDrawQuadrupledQuadStream (game/QuadrupledQuadStream.c) at a different address - same 4-field/
 * 8-byte record, each field written 4 times. Real purpose and
 * struct/field names unconfirmed.
 */
void *MaybeDrawQuadrupledQuadStream2(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, (u16) ((count * 4) & 0xFFFC));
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
        GXWGFifo.u16 = *(u16 *) (data + 6);
        GXWGFifo.u16 = *(u16 *) (data + 6);
        GXWGFifo.u16 = *(u16 *) (data + 6);
        GXWGFifo.u16 = *(u16 *) (data + 6);
        data += 8;
    }
    return data;
}
