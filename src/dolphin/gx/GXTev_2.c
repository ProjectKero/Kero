#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXTev.h>

/* GX_SET_REG (GXFifo.h) expands through __rlwimi - a plain extern with this
 * exact name is what makes MWCC recognize it as a builtin (see GXInit.c). */
extern int __rlwimi(int, int, int, int, int);

/**
 * @note Address: 0x800EEDEC
 * @note Size: 0x44
 *
 * Direct port of pikmin2's real GXTev.c GXSetTevColorIn. Prepended here
 * since contiguous with GXSetTevAlphaIn below.
 */
void GXSetTevColorIn(GXTevStageID stage, GXTevColorArg a, GXTevColorArg b, GXTevColorArg c, GXTevColorArg d) {
    u32 tevReg = __GXData->tevc[stage];

    GX_SET_REG(tevReg, a, 16, 19);
    GX_SET_REG(tevReg, b, 20, 23);
    GX_SET_REG(tevReg, c, 24, 27);
    GX_SET_REG(tevReg, d, 28, 31);

    GX_BP_LOAD_REG(tevReg);

    __GXData->tevc[stage] = tevReg;
    __GXData->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800EEE30
 * @note Size: 0x44
 *
 * Direct port of pikmin2's real GXTev.c GXSetTevAlphaIn. Contiguous with
 * GXSetTevColorIn above.
 */
void GXSetTevAlphaIn(GXTevStageID stage, GXTevAlphaArg a, GXTevAlphaArg b, GXTevAlphaArg c, GXTevAlphaArg d) {
    u32 tevReg = __GXData->teva[stage];

    GX_SET_REG(tevReg, a, 16, 18);
    GX_SET_REG(tevReg, b, 19, 21);
    GX_SET_REG(tevReg, c, 22, 24);
    GX_SET_REG(tevReg, d, 25, 27);

    GX_BP_LOAD_REG(tevReg);

    __GXData->teva[stage] = tevReg;
    __GXData->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800EEE74
 * @note Size: 0x68
 *
 * Direct port of pikmin2's real GXTev.c GXSetTevColorOp. Contiguous with
 * GXSetTevAlphaIn above.
 */
void GXSetTevColorOp(GXTevStageID stage, GXTevOp op, GXTevBias bias, GXTevScale scale, GXBool doClamp, GXTevRegID outReg) {
    u32 tevReg = __GXData->tevc[stage];
    GX_SET_REG(tevReg, op & 1, 13, 13);

    if (op <= 1) {
        GX_SET_REG(tevReg, scale, 10, 11);
        GX_SET_REG(tevReg, bias, 14, 15);
    } else {
        GX_SET_REG(tevReg, (op >> 1) & 3, 10, 11);
        GX_SET_REG(tevReg, 3, 14, 15);
    }

    GX_SET_REG(tevReg, doClamp, 12, 12);
    GX_SET_REG(tevReg, outReg, 8, 9);

    GX_BP_LOAD_REG(tevReg);

    __GXData->tevc[stage] = tevReg;
    __GXData->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800EEEDC
 * @note Size: 0x68
 *
 * Direct port of pikmin2's real GXTev.c GXSetTevAlphaOp. Contiguous with
 * GXSetTevColorOp above.
 */
void GXSetTevAlphaOp(GXTevStageID stage, GXTevOp op, GXTevBias bias, GXTevScale scale, GXBool doClamp, GXTevRegID outReg) {
    u32 tevReg = __GXData->teva[stage];
    GX_SET_REG(tevReg, op & 1, 13, 13);

    if (op <= 1) {
        GX_SET_REG(tevReg, scale, 10, 11);
        GX_SET_REG(tevReg, bias, 14, 15);
    } else {
        GX_SET_REG(tevReg, (op >> 1) & 3, 10, 11);
        GX_SET_REG(tevReg, 3, 14, 15);
    }

    GX_SET_REG(tevReg, doClamp, 12, 12);
    GX_SET_REG(tevReg, outReg, 8, 9);

    GX_BP_LOAD_REG(tevReg);

    __GXData->teva[stage] = tevReg;
    __GXData->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800EEF44
 * @note Size: 0x7C
 *
 * Direct port of pikmin2's real GXTev.c GXSetTevColor. Contiguous with
 * GXSetTevAlphaOp above.
 */
void GXSetTevColor(GXTevRegID reg, GXColor color) {
    u32 ra = 0;
    u32 bg = 0;

    GX_SET_REG(ra, color.r, 21, 31);
    GX_SET_REG(ra, color.a, 9, 19);
    GX_SET_REG(bg, color.b, 21, 31);
    GX_SET_REG(bg, color.g, 9, 19);

    GX_SET_REG(ra, 0xE0 + reg * 2, 0, 7);
    GX_SET_REG(bg, 0xE1 + reg * 2, 0, 7);

    GX_BP_LOAD_REG(ra);
    GX_BP_LOAD_REG(bg);
    GX_BP_LOAD_REG(bg);
    GX_BP_LOAD_REG(bg);

    __GXData->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800EEFC0
 * @note Size: 0x7C
 *
 * Direct port of pikmin2's real GXTev.c GXSetTevColorS10. Contiguous with
 * GXSetTevColor above.
 */
void GXSetTevColorS10(GXTevRegID reg, GXColorS10 color) {
    u32 ra, bg;

    ra = 0;
    GX_SET_REG(ra, color.r & 0x7ff, 21, 31);
    GX_SET_REG(ra, color.a & 0x7ff, 9, 19);
    GX_SET_REG(ra, GX_BP_REG_TEVREG0LO + reg * 2, 0, 7);

    bg = 0;
    GX_SET_REG(bg, color.b & 0x7ff, 21, 31);
    GX_SET_REG(bg, color.g & 0x7ff, 9, 19);
    GX_SET_REG(bg, GX_BP_REG_TEVREG0HI + reg * 2, 0, 7);

    GX_BP_LOAD_REG(ra);

    GX_BP_LOAD_REG(bg);
    GX_BP_LOAD_REG(bg);
    GX_BP_LOAD_REG(bg);

    __GXData->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800EF03C
 * @note Size: 0x74
 *
 * Direct port of pikmin2's real GXTev.c GXSetTevKColor. Contiguous with
 * GXSetTevColorS10 above.
 */
void GXSetTevKColor(GXTevKColorID id, GXColor color) {
    u32 ra;
    u32 bg;

    ra = 0;
    GX_SET_REG(ra, color.r, 24, 31);
    GX_SET_REG(ra, color.a, 12, 19);
    GX_SET_REG(ra, 8, 8, 11);
    GX_SET_REG(ra, 0xE0 + id * 2, 0, 7);

    bg = 0;
    GX_SET_REG(bg, color.b, 24, 31);
    GX_SET_REG(bg, color.g, 12, 19);
    GX_SET_REG(bg, 8, 8, 11);
    GX_SET_REG(bg, 0xE1 + id * 2, 0, 7);

    GX_BP_LOAD_REG(ra);
    GX_BP_LOAD_REG(bg);

    __GXData->bpSentNot = GX_FALSE;
}

/**
 * @note Address: 0x800EF0B0
 * @note Size: 0x5C
 *
 * Real logic 100% - direct port of pikmin2's real GXTev.c
 * GXSetTevKColorSel. NOT byte-matched: the __GXData-load-scheduling gap
 * (same class as GXClearBoundingBox/GXSetFieldMask/GXSetClipMode/
 * GXSetNumChans - see kero_mwcc_typedef_register_alloc memory); tried
 * caching __GXData into a local `GXData* gx` (made it worse, 14 diffs vs
 * 12, reverted). Own file since not contiguous with GXTev.c's
 * GXSetNumTevStages claim.
 */
void GXSetTevKColorSel(GXTevStageID stage, GXTevKColorSel sel) {
    u32* reg = &__GXData->tevKsel[stage >> 1];

    if (stage & 1) {
        GX_SET_REG(*reg, sel, 13, 17);
    } else {
        GX_SET_REG(*reg, sel, 23, 27);
    }

    GX_BP_LOAD_REG(*reg);

    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EF10C
 * @note Size: 0x5C
 *
 * Real logic 100% - direct port of pikmin2's real GXTev.c
 * GXSetTevKAlphaSel. NOT byte-matched: same __GXData-load-scheduling gap
 * as GXSetTevKColorSel above. Contiguous with GXSetTevKColorSel above.
 */
void GXSetTevKAlphaSel(GXTevStageID stage, GXTevKAlphaSel sel) {
    u32* reg = &__GXData->tevKsel[stage >> 1];

    if (stage & 1) {
        GX_SET_REG(*reg, sel, 8, 12);
    } else {
        GX_SET_REG(*reg, sel, 18, 22);
    }

    GX_BP_LOAD_REG(*reg);

    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EF168
 * @note Size: 0x48
 *
 * Direct port of pikmin2's real GXTev.c GXSetTevSwapMode. Contiguous with
 * GXSetTevKAlphaSel above.
 */
void GXSetTevSwapMode(GXTevStageID stage, GXTevSwapSel rasSel, GXTevSwapSel texSel) {
    u32* reg = &__GXData->teva[stage];
    GX_SET_REG(*reg, rasSel, 30, 31);
    GX_SET_REG(*reg, texSel, 28, 29);

    GX_BP_LOAD_REG(*reg);

    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EF1B0
 * @note Size: 0x80
 *
 * Direct port of pikmin2's real GXTev.c GXSetTevSwapModeTable. Contiguous
 * with GXSetTevSwapMode above.
 */
void GXSetTevSwapModeTable(GXTevSwapSel table, GXTevColorChan red, GXTevColorChan green, GXTevColorChan blue, GXTevColorChan alpha) {
    u32* reg;

    reg = &__GXData->tevKsel[table << 1];
    GX_SET_REG(*reg, red, 30, 31);
    GX_SET_REG(*reg, green, 28, 29);

    GX_BP_LOAD_REG(*reg);

    reg = &__GXData->tevKsel[(table << 1) + 1];
    GX_SET_REG(*reg, blue, 30, 31);
    GX_SET_REG(*reg, alpha, 28, 29);

    GX_BP_LOAD_REG(*reg);

    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EF230
 * @note Size: 0x44
 *
 * Direct port of pikmin2's real GXTev.c GXSetAlphaCompare. Contiguous with
 * GXSetTevSwapModeTable above.
 */
void GXSetAlphaCompare(GXCompare comp0, u8 ref0, GXAlphaOp op, GXCompare comp1, u8 ref1) {
    u32 reg = 0xF3000000;

    GX_SET_REG(reg, ref0, 24, 31);
    GX_SET_REG(reg, ref1, 16, 23);
    GX_SET_REG(reg, comp0, 13, 15);
    GX_SET_REG(reg, comp1, 10, 12);
    GX_SET_REG(reg, op, 8, 9);

    GX_BP_LOAD_REG(reg);

    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EF274
 * @note Size: 0x8C
 *
 * Direct port of pikmin2's real GXTev.c GXSetZTexture. Contiguous with
 * GXSetAlphaCompare above.
 */
void GXSetZTexture(GXZTexOp op, GXTexFmt format, u32 bias) {
    u32 val1;
    u32 val2;
    u32 val3;

    val1 = 0;
    GX_SET_REG(val1, bias, 8, 31);
    GX_SET_REG(val1, 0xF4, 0, 7);

    val2 = 0;
    switch (format) {
    case 0x11: /* GX_TF_Z8 */
        val3 = 0;
        break;
    case 0x13: /* GX_TF_Z16 */
        val3 = 1;
        break;
    case 0x16: /* GX_TF_Z24X8 */
        val3 = 2;
        break;
    default:
        val3 = 2;
        break;
    }

    GX_SET_REG(val2, val3, 30, 31);
    GX_SET_REG(val2, op, 28, 29);
    GX_SET_REG(val2, 0xF5, 0, 7);

    GX_BP_LOAD_REG(val1);

    GX_BP_LOAD_REG(val2);

    __GXData->bpSentNot = 0;
}
