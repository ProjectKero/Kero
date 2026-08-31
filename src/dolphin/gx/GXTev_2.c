#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>

/* GX_SET_REG (GXFifo.h) expands through __rlwimi - a plain extern with this
 * exact name is what makes MWCC recognize it as a builtin (see GXInit.c). */
extern int __rlwimi(int, int, int, int, int);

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
void GXSetTevKColorSel(s32 stage, s32 sel) {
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
void GXSetTevKAlphaSel(s32 stage, s32 sel) {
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
void GXSetTevSwapMode(s32 stage, s32 rasSel, s32 texSel) {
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
void GXSetTevSwapModeTable(s32 table, s32 red, s32 green, s32 blue, s32 alpha) {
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
void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1) {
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
void GXSetZTexture(s32 op, s32 format, u32 bias) {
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
