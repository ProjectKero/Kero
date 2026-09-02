#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B8E68
 * @note Size: 0xC4
 *
 * Confirmed via ground-truth disasm (matches this translation exactly).
 * GX_TRIANGLES sibling of the block E small-record family
 * (game/SextupledQuadStream.c and friends): only 3 u16 fields per
 * 6-byte record, each written 4 times. Real purpose and struct/field
 * names unconfirmed.
 */
void *MaybeDrawQuadrupledTriStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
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
