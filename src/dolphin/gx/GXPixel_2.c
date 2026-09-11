#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXPixel.h>
#include <dolphin/gx/GXIntrinsics.h>

/**
 * @note Address: 0x800EF4C4
 * @note Size: 0x224
 *
 * Direct port of pikmin2's real GXPixel.c GXSetFog. Own file (GXPixel_2.c)
 * since not contiguous with GXTev.c's GXSetNumTevStages claim above or
 * GXPixel.c's own claim below - fills the gap between them exactly
 * (0x800EF4C4-0x800EF80C == GXSetFog's 0x224 + GXSetFogRangeAdj's 0x124).
 * Real logic 100% correct (raw_bytes_match: 0 real byte differences,
 * confirmed via tools/elfutil.py rawdiff) - the only residual is the
 * well-established anonymous-vs-named-symbol class already documented
 * project-wide (see e.g. dolphin/gx/GXTexture_2.c's own comment):
 * standalone-compiling this single TU for objdiff comparison can't know
 * retail's real link-time addresses for this function's float/double
 * literal pool entries (0.0f/1.0f/0.5f/2.0f/8388638.0f plus 2 compiler-
 * generated int-to-double conversion biases), so MWCC assigns its own
 * fresh anonymous `@N` labels instead of symbols.txt's real
 * lbl_8029F868/86C/70/78/80/88/90/98 names - same address, same bytes,
 * different symbol name only. Tried substituting explicit
 * `extern const f32/double lbl_...` declarations for each literal (the
 * fix that worked for GXFrameBuf_5.c's lbl_8029F7D0): this actually
 * REGRESSED the match (11 relocation-only diffs -> 25 diffs including
 * real raw-byte differences) - unlike the single-reference 256.0f case,
 * naming these literals perturbs MWCC's own -O4 code shape for the
 * surrounding while-loop comparisons. Reverted; kept as pikmin2's raw
 * literals instead.
 */
void GXSetFog(GXFogType type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color) {
    f32 a, c;
    u32 aBits, cBits;

    u32 fogColorReg = 0;
    u32 fogParamReg0 = 0;
    u32 fogParamReg1 = 0;
    u32 fogParamReg2 = 0;
    u32 fogParamReg3 = 0;

    u32 fsel = type & 7;
    BOOL isOrtho = (type >> 3) & 1;

    if (isOrtho) {
        if (farz == nearz || endz == startz) {
            a = 0.0f;
            c = 0.0f;
        } else {
            a = (1.0f / (endz - startz)) * (farz - nearz);
            c = (1.0f / (endz - startz)) * (startz - nearz);
        }
    } else {
        f32 tmpA, tmpB, tmpC;
        u32 expB, magB, shiftB;

        if (farz == nearz || endz == startz) {
            tmpA = 0.0f;
            tmpB = 0.5f;
            tmpC = 0.0f;
        } else {
            tmpA = (farz * nearz) / ((farz - nearz) * (endz - startz));
            tmpB = farz / (farz - nearz);
            tmpC = startz / (endz - startz);
        }

        expB = 0;
        while (tmpB > 1.0) {
            tmpB /= 2.0f;
            expB++;
        }
        while (tmpB > 0.0f && tmpB < 0.5) {
            tmpB *= 2.0f;
            expB--;
        }

        a = tmpA / (1 << (expB + 1));
        magB = 8388638.0f * tmpB;
        shiftB = expB + 1;
        c = tmpC;

        GX_SET_REG(fogParamReg1, magB, GX_BP_FOGPARAM1_B_MAG_ST, GX_BP_FOGPARAM1_B_MAG_END);
        GX_SET_REG(fogParamReg2, shiftB, GX_BP_FOGPARAM2_B_SHIFT_ST, GX_BP_FOGPARAM2_B_SHIFT_END);

        GX_SET_REG(fogParamReg1, GX_BP_REG_FOGPARAM1, 0, 7);
        GX_SET_REG(fogParamReg2, GX_BP_REG_FOGPARAM2, 0, 7);
    }

    aBits = *(u32 *) &a;
    cBits = *(u32 *) &c;

    GX_SET_REG(fogParamReg0, aBits >> 12, GX_BP_FOGPARAM0_A_MANT_ST, GX_BP_FOGPARAM0_A_MANT_END);
    GX_SET_REG(fogParamReg0, aBits >> 23, GX_BP_FOGPARAM0_A_EXP_ST, GX_BP_FOGPARAM0_A_EXP_END);
    GX_SET_REG(fogParamReg0, aBits >> 31, GX_BP_FOGPARAM0_A_SIGN_ST, GX_BP_FOGPARAM0_A_SIGN_END);

    GX_SET_REG(fogParamReg0, GX_BP_REG_FOGPARAM0, 0, 7);

    GX_SET_REG(fogParamReg3, cBits >> 12, GX_BP_FOGPARAM3_C_MANT_ST, GX_BP_FOGPARAM3_C_MANT_END);
    GX_SET_REG(fogParamReg3, cBits >> 23, GX_BP_FOGPARAM3_C_EXP_ST, GX_BP_FOGPARAM3_C_EXP_END);
    GX_SET_REG(fogParamReg3, cBits >> 31, GX_BP_FOGPARAM3_C_SIGN_ST, GX_BP_FOGPARAM3_C_SIGN_END);

    GX_SET_REG(fogParamReg3, isOrtho, GX_BP_FOGPARAM3_PROJ_ST, GX_BP_FOGPARAM3_PROJ_END);
    GX_SET_REG(fogParamReg3, fsel, GX_BP_FOGPARAM3_FSEL_ST, GX_BP_FOGPARAM3_FSEL_END);

    GX_SET_REG(fogParamReg3, GX_BP_REG_FOGPARAM3, 0, 7);

    GX_SET_REG(fogColorReg, color.b, GX_BP_FOGCOLOR_RGB_ST + 16, GX_BP_FOGCOLOR_RGB_END);
    GX_SET_REG(fogColorReg, color.g, GX_BP_FOGCOLOR_RGB_ST + 8, GX_BP_FOGCOLOR_RGB_END - 8);
    GX_SET_REG(fogColorReg, color.r, GX_BP_FOGCOLOR_RGB_ST + 0, GX_BP_FOGCOLOR_RGB_END - 16);
    GX_SET_REG(fogColorReg, GX_BP_REG_FOGCOLOR, 0, 7);

    GX_BP_LOAD_REG(fogParamReg0);
    GX_BP_LOAD_REG(fogParamReg1);
    GX_BP_LOAD_REG(fogParamReg2);
    GX_BP_LOAD_REG(fogParamReg3);
    GX_BP_LOAD_REG(fogColorReg);

    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EF6E8
 * @note Size: 0x124
 *
 * Direct port of pikmin2's real GXPixel.c GXSetFogRangeAdj. Contiguous
 * with GXSetFog above - fills this file's whole claim. TRUE 100% -
 * raw_bytes_match confirms 0 real differences (tools/elfutil.py rawdiff:
 * IDENTICAL).
 */
void GXSetFogRangeAdj(GXBool enable, u16 center, GXFogAdjTable *table) {
    u32 fogRangeReg;
    u32 fogRangeRegK;
    u32 i;

    if (enable) {
        for (i = 0; i < 10; i += 2) {
            fogRangeRegK = 0;
            GX_SET_REG(fogRangeRegK, table->fogVals[i], GX_BP_FOGRANGEK_HI_ST, GX_BP_FOGRANGEK_HI_END);
            GX_SET_REG(fogRangeRegK, table->fogVals[i + 1], GX_BP_FOGRANGEK_LO_ST, GX_BP_FOGRANGEK_LO_END);
            GX_SET_REG(fogRangeRegK, GX_BP_REG_FOGRANGEK0 + (i / 2), 0, 7);
            GX_BP_LOAD_REG(fogRangeRegK);
        }
    }

    fogRangeReg = 0;
    GX_SET_REG(fogRangeReg, center + 342, GX_BP_FOGRANGE_CENTER_ST, GX_BP_FOGRANGE_CENTER_END);
    GX_SET_REG(fogRangeReg, enable, GX_BP_FOGRANGE_ENABLED_ST, GX_BP_FOGRANGE_ENABLED_END);
    GX_SET_REG(fogRangeReg, GX_BP_REG_FOGRANGE, 0, 7);
    GX_BP_LOAD_REG(fogRangeReg);

    __GXData->bpSentNot = 0;
}
