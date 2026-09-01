#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>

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
