#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B7DDC
 * @note Size: 0x104
 *
 * true 100% - see game/DrawTripledQuadStream.c for why the redundant
 * `& 0xFFFC` mask on `count * 4` had to be dropped (it perturbed
 * MWCC's GXBegin call-argument scheduling despite being a
 * mathematical no-op). Same shape as
 * MaybeDrawTripledQuadStream (game/DrawTripledQuadStream.c), but writes
 * each 0x10-byte record's 8 u16 fields an alternating 3/2/3/2/3/2/3/2
 * number of times instead of 3 each. Real purpose and struct/field
 * names unconfirmed.
 * Field/attribute order (POS/NRM/CLR0/TEX0-TEX4, all GX_INDEX16)
 * confirmed via game/DrawTripledQuadStream.c's vtxfmt trace.
 */
void *MaybeDrawAlternatingQuadStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_QUADS, vtxfmt, (u16) (count * 4));
    for (i = 0; i < count; i++) {
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXNormal1x16(*(u16 *) (data + 2));
        GXNormal1x16(*(u16 *) (data + 2));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 0xA));
        GXTexCoord1x16(*(u16 *) (data + 0xA));
        GXTexCoord1x16(*(u16 *) (data + 0xC));
        GXTexCoord1x16(*(u16 *) (data + 0xC));
        GXTexCoord1x16(*(u16 *) (data + 0xC));
        GXTexCoord1x16(*(u16 *) (data + 0xE));
        GXTexCoord1x16(*(u16 *) (data + 0xE));
        data += 0x10;
    }
    GXEnd();
    return data;
}
