#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXTev.h>
#include <dolphin/gx/GXIntrinsics.h>

/**
 * @note Address: 0x800EEDEC
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXTev.c GXSetTevColorIn.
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
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXTev.c GXSetTevAlphaIn.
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
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXTev.c GXSetTevColorOp.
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
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXTev.c GXSetTevAlphaOp.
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
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXTev.c GXSetTevColor.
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
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXTev.c GXSetTevColorS10.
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
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXTev.c GXSetTevKColor.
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
 * @note Match: 100% (fuzzy)
 *
 * Real logic 100% - direct port of pikmin2's real GXTev.c
 * GXSetTevKColorSel. NOT byte-matched: the __GXData-load-scheduling gap
 * (same class as GXClearBoundingBox/GXSetFieldMask/GXSetClipMode/
 * GXSetNumChans - see kero_mwcc_typedef_register_alloc memory); tried
 * caching __GXData into a local `GXData* gx` (made it worse, 14 diffs vs
 * 12, reverted).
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
 * @note Match: 100% (fuzzy)
 *
 * Real logic 100% - direct port of pikmin2's real GXTev.c
 * GXSetTevKAlphaSel. NOT byte-matched: same __GXData-load-scheduling gap
 * as GXSetTevKColorSel above.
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
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXTev.c GXSetTevSwapMode.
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
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXTev.c GXSetTevSwapModeTable.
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
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXTev.c GXSetAlphaCompare.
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
 * @note Match: 100% (fuzzy)
 *
 * Direct port of pikmin2's real GXTev.c GXSetZTexture.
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

/**
 * @note Address: 0x800EF300
 * @note Size: 0x19C
 * @note Match: 100.00% (fuzzy)
 *
 * Direct port of pikmin2's real GXTev.c GXSetTevOrder (byte-identical
 * size/shape). Also mirrored 1:1 by game/TevStageSetters.c's own
 * SetTevOrder helper (its doc comment already documents this exact
 * (stage, texCoord, texMap, channel) argument shape, and the 0xFF
 * GX_TEXMAP_NULL sentinel it writes). c2r[] maps GXChannelID (0-8) to
 * the BP TREF "color channel ID" field's own 3-bit encoding. Needed a
 * `.data 0x8025A310-0x8025A338` claim for this file-local `c2r[]` table,
 * otherwise it falls into the generic unclaimed-.data catch-all (surfaces
 * as a c2r$90-vs-lbl_8025A310 relocation-naming artifact, not a real diff).
 */
void GXSetTevOrder(GXTevStageID stage, GXTexCoordID coord, GXTexMapID map, GXChannelID color) {
    static s32 c2r[] = { 0, 1, 0, 1, 0, 1, 7, 5, 6 };

    u32* reg;
    u32 tempMap;
    u32 tempCoord;

    reg = &__GXData->tref[stage / 2];
    __GXData->texmapId[stage] = map;

    tempMap = map & ~0x100;
    tempMap = (tempMap >= GX_MAX_TEXMAP) ? GX_TEXMAP0 : tempMap;

    if (coord >= GX_MAX_TEXCOORD) {
        tempCoord = GX_TEXCOORD0;
        __GXData->tevTcEnab = __GXData->tevTcEnab & ~(1 << stage);
    } else {
        tempCoord = coord;
        __GXData->tevTcEnab = __GXData->tevTcEnab | (1 << stage);
    }

    if (stage & 1) {
        GX_SET_REG(*reg, tempMap, 17, 19);
        GX_SET_REG(*reg, tempCoord, 14, 16);
        GX_SET_REG(*reg, (color == GX_COLOR_NULL ? 7 : c2r[color]), 10, 12);
        GX_SET_REG(*reg, ((map != GX_TEXMAP_NULL) && !(map & 0x100)), 13, 13);
    } else {
        GX_SET_REG(*reg, tempMap, 29, 31);
        GX_SET_REG(*reg, tempCoord, 26, 28);
        GX_SET_REG(*reg, (color == GX_COLOR_NULL ? 7 : c2r[color]), 22, 24);
        GX_SET_REG(*reg, ((map != GX_TEXMAP_NULL) && !(map & 0x100)), 25, 25);
    }

    GX_BP_LOAD_REG(*reg);

    __GXData->bpSentNot = 0;
    __GXData->dirtyState |= 1;
}

/**
 * @note Address: 0x800EF49C
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Real address confirmed via direct disasm (count-1 packed into genMode
 * bits 18-21 via `rlwimi ...,0xa,0x12,0x15`, dirtyState|=4, no XF write)
 * which matches pikmin2's real GXTev.c GXSetNumTevStages byte-for-byte in
 * shape/size. Fused into this file 2026-09-12 (address-contiguous, real
 * pikmin2 GXTev.c match confirmed independently for every function above
 * and this one).
 */
void GXSetNumTevStages(u8 count) {
    GX_SET_REG(__GXData->genMode, count - 1, 18, 21);
    __GXData->dirtyState |= 4;
}
