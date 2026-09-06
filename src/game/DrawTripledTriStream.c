#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B7FEC
 * @note Size: 0xF4
 *
 * Confirmed via ground-truth disasm (matches this translation exactly).
 * Same family as MaybeDrawTripledQuadStream (game/DrawTripledQuadStream.c)
 * but draws GX_TRIANGLES over a stream of 0xC-byte records (3 u16
 * fields), vertex count `count * 3`, writing each field 3 times. Real
 * purpose and struct/field names unconfirmed.
 * Field/attribute order (POS/NRM/CLR0/TEX0-TEX4, all GX_INDEX16)
 * confirmed via game/DrawTripledQuadStream.c's vtxfmt trace.
 */
void *MaybeDrawTripledTriStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, (u16) (count * 3));
    for (i = 0; i < count; i++) {
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 0xA));
        GXTexCoord1x16(*(u16 *) (data + 0xA));
        GXTexCoord1x16(*(u16 *) (data + 0xA));
        data += 0xC;
    }
    GXEnd();
    return data;
}
