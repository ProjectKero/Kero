#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFrameBuf.h>

/* GX_SET_REG (GXFifo.h) expands through __rlwimi - a plain extern with this
 * exact name is what makes MWCC recognize it as a builtin (see GXInit.c). */
extern int __rlwimi(int, int, int, int, int);

/**
 * @note Address: 0x800ECC9C
 * @note Size: 0xCC
 *
 * Direct port of pikmin2's real GXFrameBuf.c GXSetDispCopyYScale, with
 * __GXGetNumXfbLines (pikmin2 Address: N/A, always inlined) written
 * inline matching that convention. Prepended here since contiguous with
 * GXSetCopyClear below.
 */
u32 GXSetDispCopyYScale(f32 vertScale) {
    u32 scale;
    u8 check;
    u32 height;
    u32 reg;
    u32 numLines;
    u32 actualHeight;
    u32 newScale;

    scale = (u32) (256.0f / vertScale) & 0x1FF;
    check = (scale != 0x100);

    reg = 0;
    GX_SET_REG(reg, scale, 23, 31);
    GX_SET_REG(reg, 0x4E, 0, 7);
    GX_BP_LOAD_REG(reg);
    __GXData->bpSentNot = 0;

    GX_SET_REG(__GXData->cpDisp, check, 21, 21);

    height = (__GXData->cpDispSize >> 10 & 0x3FF) + 1;

    numLines = (height - 1) * 0x100;
    actualHeight = (numLines / scale) + 1;

    newScale = scale;

    if (newScale > 0x80 && newScale < 0x100) {
        while (newScale % 2 == 0) {
            newScale /= 2;
        }

        if (height % newScale == 0) {
            actualHeight++;
        }
    }

    if (actualHeight > 0x400) {
        actualHeight = 0x400;
    }

    return actualHeight;
}

/**
 * @note Address: 0x800ECD68
 * @note Size: 0x78
 *
 * Direct port of pikmin2's real GXFrameBuf.c GXSetCopyClear. Own file
 * since not contiguous with GXFrameBuf.c/_2.c/_3.c/_4.c's claims.
 */
void GXSetCopyClear(GXColor color, u32 clearZ) {
    u32 reg = 0;
    GX_SET_REG(reg, color.r, 24, 31);
    GX_SET_REG(reg, color.a, 16, 23);
    GX_SET_REG(reg, 0x4F, 0, 7);
    GX_BP_LOAD_REG(reg);

    reg = 0;
    GX_SET_REG(reg, color.b, 24, 31);
    GX_SET_REG(reg, color.g, 16, 23);
    GX_SET_REG(reg, 0x50, 0, 7);
    GX_BP_LOAD_REG(reg);

    reg = 0;
    GX_SET_REG(reg, clearZ, 8, 31);
    GX_SET_REG(reg, 0x51, 0, 7);
    GX_BP_LOAD_REG(reg);

    __GXData->bpSentNot = 0;
}
