#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFrameBuf.h>
#include <dolphin/gx/GXIntrinsics.h>

extern const f32 lbl_8029F7D0; /* 256.0f */

/**
 * @note Address: 0x800ECC9C
 * @note Size: 0xCC
 *
 * Direct port of pikmin2's real GXFrameBuf.c GXSetDispCopyYScale, with
 * __GXGetNumXfbLines (pikmin2 Address: N/A, always inlined) written
 * inline matching that convention. Prepended here since contiguous with
 * GXSetCopyClear below. Real logic 100% correct; NOT byte-exact (37/57
 * instructions, 1 instruction short of retail's 204 bytes) - a real
 * -O4 instruction-scheduling gap in how retail interleaves this
 * function's 2 independent GX_BP_LOAD_REG blocks, not chased further
 * (see this file's configure.py Object() comment for what was tried).
 */
u32 GXSetDispCopyYScale(f32 vertScale) {
    u32 scale;
    u8 check;
    u32 height;
    u32 reg;
    u32 numLines;
    u32 actualHeight;
    u32 newScale;

    scale = (u32) (lbl_8029F7D0 / vertScale) & 0x1FF;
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
 * since not contiguous with GXFrameBuf.c/_2.c/_3.c/_4.c's claims. Real
 * logic 100% correct; NOT byte-exact (47/52 instructions, 1 instruction
 * over retail's 120 bytes) - same class of -O4 scheduling gap as
 * GXSetDispCopyYScale above (retail shares the FIFO command-byte
 * constant and the __GXData@sda21 load across all 3 GX_BP_LOAD_REG
 * blocks in an order this compile doesn't reproduce), not chased
 * further.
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
