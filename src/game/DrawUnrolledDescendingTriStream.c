#include <dolphin/types.h>
#include <dolphin/gx.h>

/**
 * @note Address: 0x800B871C
 * @note Size: 0x15C
 * @note Match: 100%
 *
 * Draws a GX_TRIANGLES stream from packed 0xC-byte records, writing
 * each of 6 fields (POS/NRM/CLR0/TEX0/TEX1/TEX2, all GX_INDEX16)
 * either 2 or 1 times per record. Despite the "Unrolled" name, this is
 * a plain per-record `for` loop, not manually unrolled at the source
 * level - MWCC's own -O4 auto-unroller doubles the loop body into
 * retail's mtctr/bdnz main+remainder pair; hand-unrolling the C
 * defeats that auto-unroller and must not be reintroduced.
 */
void *MaybeDrawUnrolledDescendingTriStream(GXVtxFmt vtxfmt, s32 count, u8 *data) {
    s32 i;

    GXBegin(GX_TRIANGLES, vtxfmt, (u16) (count * 3));
    for (i = 0; i < count; i++) {
        GXPosition1x16(*(u16 *) (data + 0));
        GXPosition1x16(*(u16 *) (data + 0));
        GXNormal1x16(*(u16 *) (data + 2));
        GXColor1x16(*(u16 *) (data + 4));
        GXColor1x16(*(u16 *) (data + 4));
        GXTexCoord1x16(*(u16 *) (data + 6));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 8));
        GXTexCoord1x16(*(u16 *) (data + 0xA));
        data += 0xC;
    }
    GXEnd();
    return data;
}
