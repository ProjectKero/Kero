#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>

/* GX_SET_REG (GXFifo.h) expands through __rlwimi - a plain extern with this
 * exact name is what makes MWCC recognize it as a builtin (see GXInit.c). */
extern int __rlwimi(int, int, int, int, int);

#define GXCOLOR_AS_U32(color) (*((u32*)&(color)))

/**
 * @note Address: 0x800ED740
 * @note Size: 0xF0
 *
 * Direct port of pikmin2's real GXLight.c GXSetChanAmbColor. Prepended
 * here since contiguous with GXSetChanMatColor below.
 */
void GXSetChanAmbColor(s32 channel, GXColor color) {
    u32 reg;
    u32 rgb;
    u32 colorID;

    switch (channel) {
    case 0: /* GX_COLOR0 */
        rgb = __GXData->ambColor[0];
        reg = GX_SET_TRUNC(GXCOLOR_AS_U32(color) & ~0xff, rgb, 24, 31);
        colorID = 0;
        break;
    case 1: /* GX_COLOR1 */
        rgb = __GXData->ambColor[1];
        reg = GX_SET_TRUNC(GXCOLOR_AS_U32(color) & ~0xff, rgb, 24, 31);
        colorID = 1;
        break;
    case 2: /* GX_ALPHA0 */
        reg = __GXData->ambColor[0];
        reg = GX_SET_TRUNC(reg, color.a, 24, 31);
        colorID = 0;
        break;
    case 3: /* GX_ALPHA1 */
        reg = __GXData->ambColor[1];
        reg = GX_SET_TRUNC(reg, color.a, 24, 31);
        colorID = 1;
        break;
    case 4: /* GX_COLOR0A0 */
        reg = GXCOLOR_AS_U32(color);
        colorID = 0;
        break;
    case 5: /* GX_COLOR1A1 */
        reg = GXCOLOR_AS_U32(color);
        colorID = 1;
        break;
    default:
        return;
    }

    GX_XF_LOAD_REG(0x100A + colorID, reg);
    __GXData->bpSentNot = 1;
    __GXData->ambColor[colorID] = reg;
}

/**
 * @note Address: 0x800ED830
 * @note Size: 0xF0
 *
 * Direct port of pikmin2's real GXLight.c GXSetChanMatColor. Contiguous
 * with GXSetChanAmbColor above.
 */
void GXSetChanMatColor(s32 channel, GXColor color) {
    u32 reg = 0;
    u32 rgb;
    u32 colorID;

    switch (channel) {
    case 0: /* GX_COLOR0 */
        rgb = __GXData->matColor[0];
        reg = GX_SET_TRUNC(GXCOLOR_AS_U32(color) & ~0xff, rgb, 24, 31);
        colorID = 0;
        break;
    case 1: /* GX_COLOR1 */
        rgb = __GXData->matColor[1];
        reg = GX_SET_TRUNC(GXCOLOR_AS_U32(color) & ~0xff, rgb, 24, 31);
        colorID = 1;
        break;
    case 2: /* GX_ALPHA0 */
        reg = __GXData->matColor[0];
        reg = GX_SET_TRUNC(reg, color.a, 24, 31);
        colorID = 0;
        break;
    case 3: /* GX_ALPHA1 */
        reg = __GXData->matColor[1];
        reg = GX_SET_TRUNC(reg, color.a, 24, 31);
        colorID = 1;
        break;
    case 4: /* GX_COLOR0A0 */
        reg = GXCOLOR_AS_U32(color);
        colorID = 0;
        break;
    case 5: /* GX_COLOR1A1 */
        reg = GXCOLOR_AS_U32(color);
        colorID = 1;
        break;
    default:
        return;
    }

    GX_XF_LOAD_REG(0x100C + colorID, reg);
    __GXData->bpSentNot = 1;
    __GXData->matColor[colorID] = reg;
}

/**
 * @note Address: 0x800ED920
 * @note Size: 0x3C
 *
 * Real logic 100% verbatim - GX_SET_REG(gx->genMode, count, 25, 27);
 * GX_XF_LOAD_REG(GX_XF_REG_NUMCOLORS, count); gx->dirtyState |=
 * GX_DIRTY_GEN_MODE;, matching pikmin2's GXLight.c exactly (every
 * instruction/opcode matches, confirmed via full disasm diff). Remaining
 * gap: __GXData lands in a different register (r6 here, r7 in retail) -
 * confirmed via the permuter that this is not a source-level-fixable gap
 * (its own scorer already rates this exact C as optimal, "base score = 0",
 * meaning no textual variant it can find scores any better - the diff
 * standard-error is a pure register-allocation choice, invisible to
 * source changes). Same __GXData-load-scheduling -O4 class as
 * GXTransform.c's GXSetClipMode elsewhere in this project. Landed as one
 * of GXInit.c/__GXInitGX's ~65 real-named-but-unimplemented dependencies.
 */
void GXSetNumChans(u8 count) {
    GX_SET_REG(__GXData->genMode, count, 25, 27);
    GX_XF_LOAD_REG(0x1009, count);
    __GXData->dirtyState |= 4;
}

/**
 * @note Address: 0x800ED95C
 * @note Size: 0xB8
 *
 * Direct port of pikmin2's real GXLight.c GXSetChanCtrl. Contiguous with
 * GXSetNumChans above.
 */
void GXSetChanCtrl(s32 channel, u8 doEnable, s32 ambSrc, s32 matSrc, u32 mask, s32 diffFunc, s32 attnFunc) {
    u32 colorID = (u32) channel & 0x3;
    u32 reg = 0;

    GX_SET_REG(reg, doEnable, 30, 30);
    GX_SET_REG(reg, matSrc, 31, 31);
    GX_SET_REG(reg, ambSrc, 25, 25);
    GX_SET_REG(reg, (attnFunc == 0) ? 0 : diffFunc, 23, 24); /* GX_AF_SPEC */
    GX_SET_REG(reg, (attnFunc != 2), 22, 22); /* GX_AF_NONE */
    GX_SET_REG(reg, (attnFunc != 0), 21, 21); /* GX_AF_SPEC */

    reg = (reg & ~(0xf << 2)) | ((mask & 0xf) << 2);

    reg = (reg & ~(0xf << 11)) | (((mask >> 4) & 0xf) << 11);

    GX_XF_LOAD_REG(0x100E + colorID, reg);

    if (channel == 4) { /* GX_COLOR0A0 */
        GX_XF_LOAD_REG(0x1010, reg);
    } else if (channel == 5) { /* GX_COLOR1A1 */
        GX_XF_LOAD_REG(0x1011, reg);
    }

    __GXData->bpSentNot = 1;
}
