#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXPixel.h>
#include <dolphin/gx/GXBump.h>
#include <dolphin/gx/GXIntrinsics.h>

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
 * True 100% - direct port of pikmin2's real GXPixel.c GXSetPixelFmt,
 * matching pikmin2's own `GXBool isZ16` local type exactly (was `s32`
 * here, which flipped a register role - r0 vs r5 - across the whole
 * genMode-patch block below it). Prepended here since contiguous with
 * GXSetDither below.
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
 * True 100% - matches pikmin2's real GXPixel.c GXSetFieldMask exactly.
 * 2026-09-10: found the real cause of the previous 7/14-instruction
 * register-swap residual - pikmin2's own source never caches `__GXData`
 * into a real local pointer here at all; its `gx->bpSentNot` is just its
 * usual `#define gx __GXData` macro alias used directly on the global
 * (include/Dolphin/GX/GXData.h), a single dereference at the very end of
 * the function, not a cached pointer with a live range spanning the
 * whole body. This file's own local `GXData* gx = __GXData;` was a real
 * (if plausible-looking) extra local whose live range perturbed
 * fieldMaskReg's own register assignment; removing it and dereferencing
 * `__GXData` directly at the one real use site reproduces retail's r4
 * (__GXData)/r5 (fieldMaskReg) role assignment exactly.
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
 * Contiguous with GXSetFieldMask above.
 */
void GXSetFieldMode(GXBool texLOD, GXBool adjustAR) {
    GX_SET_REG(__GXData->lpSize, adjustAR, 9, 9);
    GX_BP_LOAD_REG(__GXData->lpSize);

    __GXFlushTextureState();
    GX_BP_LOAD_REG(0x68000000 | texLOD);
    __GXFlushTextureState();
}
