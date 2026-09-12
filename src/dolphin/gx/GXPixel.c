#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXPixel.h>
#include <dolphin/gx/GXBump.h>
#include <dolphin/gx/GXIntrinsics.h>

/**
 * @note Address: 0x800EF4C4
 * @note Size: 0x224
 *
 * Direct port of pikmin2's real GXPixel.c GXSetFog. Real logic 100%
 * correct (raw_bytes_match: 0 real byte differences) - the only residual
 * is the well-established anonymous-vs-named-symbol class already
 * documented project-wide (see e.g. dolphin/gx/GXTexture_2.c's own
 * comment): standalone-compiling this TU for objdiff comparison can't
 * know retail's real link-time addresses for this function's float/double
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
 * Direct port of pikmin2's real GXPixel.c GXSetFogRangeAdj. TRUE 100% -
 * raw_bytes_match confirms 0 real differences.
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

/**
 * @note Address: 0x800EF80C
 * @note Size: 0x54
 *
 * Direct port of pikmin2's real GXPixel.c GXSetBlendMode.
 */
void GXSetBlendMode(GXBlendMode type, GXBlendFactor srcFactor, GXBlendFactor dstFactor, GXLogicOp op) {
    u32 blendModeReg = __GXData->cmode0;
    GX_SET_REG(blendModeReg, type == 3, 20, 20); /* GX_BM_SUBTRACT */
    GX_SET_REG(blendModeReg, type, 31, 31);
    GX_SET_REG(blendModeReg, type == 2, 30, 30); /* GX_BM_LOGIC */
    GX_SET_REG(blendModeReg, op, 16, 19);
    GX_SET_REG(blendModeReg, srcFactor, 21, 23);
    GX_SET_REG(blendModeReg, dstFactor, 24, 26);

    GX_BP_LOAD_REG(blendModeReg);
    __GXData->cmode0 = blendModeReg;

    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EF860
 * @note Size: 0x2C
 *
 * True 100% - matches pikmin2's real GXPixel.c GXSetColorUpdate exactly
 * (GX_SET_REG(gx->cmode0, updateEnable, 28, 28); GX_BP_LOAD_REG(gx->cmode0);
 * gx->bpSentNot = GX_FALSE;). Real address/size confirmed via m2c/disasm
 * while landing GXInit.c/__GXInitGX - was referenced as fn_800EF860 in
 * game/RenderPipelineState.c's SetRenderOption (fixed to call this real
 * name).
 */
void GXSetColorUpdate(GXBool updateEnable) {
    u32 blendModeReg = __GXData->cmode0;
    GX_SET_REG(blendModeReg, updateEnable, 28, 28);
    GX_BP_LOAD_REG(blendModeReg);
    __GXData->cmode0 = blendModeReg;
    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EF88C
 * @note Size: 0x2C
 *
 * True 100% - matches pikmin2's real GXPixel.c GXSetAlphaUpdate exactly.
 * Was referenced as fn_800EF88C in game/RenderPipelineState.c's
 * SetRenderOption (fixed to call this real name).
 */
void GXSetAlphaUpdate(GXBool updateEnable) {
    u32 blendModeReg = __GXData->cmode0;
    GX_SET_REG(blendModeReg, updateEnable, 27, 27);
    GX_BP_LOAD_REG(blendModeReg);
    __GXData->cmode0 = blendModeReg;
    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EF8B8
 * @note Size: 0x34
 *
 * Direct port of pikmin2's real GXPixel.c GXSetZMode.
 */
void GXSetZMode(GXBool compareEnable, GXCompare func, GXBool updateEnable) {
    u32 zModeReg = __GXData->zmode;
    GX_SET_REG(zModeReg, compareEnable, 31, 31);
    GX_SET_REG(zModeReg, func, 28, 30);
    GX_SET_REG(zModeReg, updateEnable, 27, 27);
    GX_BP_LOAD_REG(zModeReg);
    __GXData->zmode = zModeReg;
    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EF8EC
 * @note Size: 0x34
 *
 * True 100% - matches pikmin2's real GXPixel.c GXSetZCompLoc exactly.
 */
void GXSetZCompLoc(GXBool beforeTex) {
    GX_SET_REG(__GXData->peCtrl, beforeTex, 25, 25);
    GX_BP_LOAD_REG(__GXData->peCtrl);
    __GXData->bpSentNot = 0;
}

/* p2f table: real .data blob, symbols.txt names it lbl_8025A338 (size
 * 0x20 = 8 words). Moved to file scope (retail's real GXSetPixelFmt uses a
 * function-local `static` too, but MWCC mangles function-local statics to
 * an anonymous "name$N" local symbol instead of the plain address-based
 * name dtk assigns the retail blob - matching lbl_8025A338 needs file
 * scope). */
static u32 lbl_8025A338[8] = { 0, 1, 2, 3, 4, 4, 4, 5 }; /* GX_PF_RGB8_Z24, GX_PF_RGBA6_Z24, GX_PF_RGB565_Z16, GX_PF_Z24, GX_PF_Y8, GX_PF_Y8, GX_PF_Y8, GX_PF_U8 */

/**
 * @note Address: 0x800EF920
 * @note Size: 0xD4
 *
 * True 100% - direct port of pikmin2's real GXPixel.c GXSetPixelFmt,
 * matching pikmin2's own `GXBool isZ16` local type exactly (was `s32`
 * here, which flipped a register role - r0 vs r5 - across the whole
 * genMode-patch block below it).
 */
void GXSetPixelFmt(GXPixelFmt pixelFmt, GXZFmt16 zFmt) {
    GXBool isZ16;
    u32 zControlRegOld = __GXData->peCtrl;

    GX_SET_REG(__GXData->peCtrl, lbl_8025A338[pixelFmt], 29, 31);
    GX_SET_REG(__GXData->peCtrl, zFmt, 26, 28);

    if (zControlRegOld != __GXData->peCtrl) {
        GX_BP_LOAD_REG(__GXData->peCtrl);
        isZ16 = (pixelFmt == 2) ? GX_TRUE : GX_FALSE; /* GX_PF_RGB565_Z16 */
        GX_SET_REG(__GXData->genMode, isZ16, 22, 22);
        __GXData->dirtyState |= 4;
    }

    if (lbl_8025A338[pixelFmt] == 4) { /* GX_PF_Y8 */
        GX_SET_REG(__GXData->cmode1, pixelFmt - 4, 21, 22);
        GX_SET_REG(__GXData->cmode1, 0x42, 0, 7);
        GX_BP_LOAD_REG(__GXData->cmode1);
    }

    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EF9F4
 * @note Size: 0x2C
 *
 * True 100% - matches pikmin2's real GXPixel.c GXSetDither exactly.
 */
void GXSetDither(GXBool dither) {
    u32 blendModeReg = __GXData->cmode0;
    GX_SET_REG(blendModeReg, dither, 29, 29);
    GX_BP_LOAD_REG(blendModeReg);
    __GXData->cmode0 = blendModeReg;
    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EFA20
 * @note Size: 0x3C
 *
 * True 100% - matches pikmin2's real GXPixel.c GXSetDstAlpha exactly.
 */
void GXSetDstAlpha(GXBool enable, u8 alpha) {
    u32 dstAlpha = __GXData->cmode1;
    GX_SET_REG(dstAlpha, alpha, 24, 31);
    GX_SET_REG(dstAlpha, enable, 23, 23);
    GX_BP_LOAD_REG(dstAlpha);
    __GXData->cmode1 = dstAlpha;
    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EFA5C
 * @note Size: 0x38
 *
 * True 100% - matches pikmin2's real GXPixel.c GXSetFieldMask exactly.
 * pikmin2's own source never caches `__GXData` into a real local pointer
 * here at all; its `gx->bpSentNot` is just its usual `#define gx __GXData`
 * macro alias used directly on the global (include/Dolphin/GX/GXData.h), a
 * single dereference at the very end of the function, not a cached
 * pointer with a live range spanning the whole body - a local
 * `GXData* gx = __GXData;` here perturbs fieldMaskReg's own register
 * assignment; dereferencing `__GXData` directly at the one real use site
 * reproduces retail's r4 (__GXData)/r5 (fieldMaskReg) role assignment
 * exactly.
 *
 * NOTE: real SDK signature is GXSetFieldMask(GXBool doOddMask, GXBool
 * doEvenMask) - odd first, even second - kept as
 * (enableEven, enableOdd) here since that's this project's existing
 * external naming; the sole call site (GXInit.c) passes symmetric
 * (1, 1) so this is a purely cosmetic divergence.
 */
void GXSetFieldMask(GXBool enableEven, GXBool enableOdd) {
    u32 fieldMaskReg = 0;
    GX_SET_REG(fieldMaskReg, enableOdd, 31, 31);
    GX_SET_REG(fieldMaskReg, enableEven, 30, 30);
    GX_SET_REG(fieldMaskReg, 0x44, 0, 7);

    GX_BP_LOAD_REG(fieldMaskReg);
    __GXData->bpSentNot = 0;
}

/**
 * @note Address: 0x800EFA94
 * @note Size: 0x78
 *
 * True 100% - matches pikmin2's real GXPixel.c GXSetFieldMode exactly.
 */
void GXSetFieldMode(GXBool texLOD, GXBool adjustAR) {
    GX_SET_REG(__GXData->lpSize, adjustAR, 9, 9);
    GX_BP_LOAD_REG(__GXData->lpSize);

    __GXFlushTextureState();
    GX_BP_LOAD_REG(0x68000000 | texLOD);
    __GXFlushTextureState();
}
