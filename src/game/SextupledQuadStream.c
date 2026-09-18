#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B88A0
 * @note Size: 0x124
 * @note Match: 100%
 *
 * true 100% - see game/DrawTripledQuadStream.c for why the redundant
 * `& 0xFFFC` mask on `count * 4` had to be dropped. New record shape
 * for the per-type callback table: only 4
 * u16 fields per 8-byte record (vs the 8-field/0x10-byte records seen
 * elsewhere), each written 6 times. Real purpose and struct/field
 * names unconfirmed.
 * Field/attribute order (POS/NRM/CLR0/TEX0-TEX4, all GX_INDEX16)
 * confirmed via game/DrawTripledQuadStream.c's vtxfmt trace.
 */
void *MaybeDrawSextupledQuadStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, (u16) (count * 4));
    for (i = 0; i < count; i++) {
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        data += 8;
    }
    GXEnd();
    return data;
}
