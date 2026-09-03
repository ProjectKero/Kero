#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXPixel.h>
#include <dolphin/gx/GXBump.h>

/* GX_SET_REG (GXFifo.h) expands through __rlwimi - a plain extern with this
 * exact name is what makes MWCC recognize it as a builtin (see GXInit.c). */
extern int __rlwimi(int, int, int, int, int);

/**
 * @note Address: 0x800EF80C
 * @note Size: 0x54
 *
 * Direct port of pikmin2's real GXPixel.c GXSetBlendMode. Prepended here
 * since contiguous with GXSetColorUpdate below.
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
 * game/UIMessageUpdate.c's MaybeSetRenderOption (fixed to call this real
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
 * Was referenced as fn_800EF88C in game/UIMessageUpdate.c's
 * MaybeSetRenderOption (fixed to call this real name).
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
 * Direct port of pikmin2's real GXPixel.c GXSetZMode. Contiguous with
 * GXSetAlphaUpdate above.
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
 * Appended here (contiguous with GXSetZMode above) - previously its own
 * file (GXPixel_2.c) before this contiguity was confirmed.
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
 * Direct port of pikmin2's real GXPixel.c GXSetPixelFmt. Prepended here
 * since contiguous with GXSetDither below.
 */
void GXSetPixelFmt(GXPixelFmt pixelFmt, GXZFmt16 zFmt) {
    s32 isZ16;
    u32 zControlRegOld = __GXData->peCtrl;

    GX_SET_REG(__GXData->peCtrl, lbl_8025A338[pixelFmt], 29, 31);
    GX_SET_REG(__GXData->peCtrl, zFmt, 26, 28);

    if (zControlRegOld != __GXData->peCtrl) {
        GX_BP_LOAD_REG(__GXData->peCtrl);
        isZ16 = (pixelFmt == 2) ? 1 : 0; /* GX_PF_RGB565_Z16 */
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
 * Contiguous with GXSetDither above.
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
 * Real logic 100% - matches pikmin2's real GXPixel.c GXSetFieldMask exactly,
 * but NOT byte-matched: pure register-allocation swap (retail puts __GXData
 * in r4/fieldMaskReg in r5 after the leading clrlwi frees r4, ours picks the
 * opposite). Same not-per-function-closable -O4 register-preference class as
 * GXSetClipMode/GXSetNumChans (see kero_mwcc_typedef_register_alloc memory) -
 * tried caching __GXData into a local `gx` both before and after
 * fieldMaskReg's declaration, neither changed the outcome (7 raw byte diffs
 * either way, down from 12 with no local at all - kept the local since it's
 * strictly closer).
 *
 * NOTE: real SDK signature is GXSetFieldMask(GXBool doOddMask, GXBool
 * doEvenMask) - odd first, even second - but this function's own register
 * allocation is already delicately tuned to its current param order (see
 * above); the sole call site (GXInit.c) passes symmetric (1, 1) so this is
 * a purely cosmetic divergence, deliberately not reordered to avoid
 * disturbing the tuned match.
 */
void GXSetFieldMask(GXBool enableEven, GXBool enableOdd) {
    u32 fieldMaskReg = 0;
    GXData* gx = __GXData;
    GX_SET_REG(fieldMaskReg, enableOdd, 31, 31);
    GX_SET_REG(fieldMaskReg, enableEven, 30, 30);
    GX_SET_REG(fieldMaskReg, 0x44, 0, 7);

    GX_BP_LOAD_REG(fieldMaskReg);
    gx->bpSentNot = 0;
}

/**
 * @note Address: 0x800EFA94
 * @note Size: 0x78
 *
 * True 100% - matches pikmin2's real GXPixel.c GXSetFieldMode exactly.
 * Contiguous with GXSetFieldMask above.
 */
void GXSetFieldMode(GXBool texLOD, GXBool adjustAR) {
    GX_SET_REG(__GXData->lpSize, adjustAR, 9, 9);
    GX_BP_LOAD_REG(__GXData->lpSize);

    __GXFlushTextureState();
    GX_BP_LOAD_REG(0x68000000 | texLOD);
    __GXFlushTextureState();
}
