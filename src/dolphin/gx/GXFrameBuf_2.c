#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFrameBuf.h>

/**
 * @note Address: 0x800EC9E8
 * @note Size: 0x24
 *
 * Direct port of pikmin2's real GXFrameBuf.c GXSetDispCopyFrame2Field. Own
 * file since it isn't address-contiguous with GXFrameBuf.c's existing
 * GXSetDispCopyGamma claim.
 */
void GXSetDispCopyFrame2Field(GXCopyMode mode) {
    GX_SET_REG(__GXData->cpDisp, mode, 18, 19);
    GX_SET_REG(__GXData->cpTex, 0, 18, 19);
}

/**
 * @note Address: 0x800ECA0C
 * @note Size: 0x58
 *
 * Direct port of pikmin2's real GXFrameBuf.c GXSetCopyClamp. Contiguous
 * with GXSetDispCopyFrame2Field above.
 */
void GXSetCopyClamp(GXFBClamp clamp) {
    s32 bit0 = clamp & 1;
    s32 bit1 = clamp & 2;
    s32 clamp1 = (bit0 == 1);
    s32 clamp2 = (bit1 == 2);
    GX_SET_REG(__GXData->cpDisp, clamp1, 31, 31);
    GX_SET_REG(__GXData->cpDisp, clamp2, 30, 30);
    GX_SET_REG(__GXData->cpTex, clamp1, 31, 31);
    GX_SET_REG(__GXData->cpTex, clamp2, 30, 30);
}
