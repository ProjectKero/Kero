#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>

/**
 * @note Address: 0x800ECFE8
 * @note Size: 0x14
 *
 * True 100% - real body is GX_SET_REG(gx->cpDisp, gamma, 23, 24), matching
 * pikmin2's GXFrameBuf.c exactly. Was an unconfirmed sweep placeholder
 * (fn_800ECFE8, raw M2C_FIELD offset access) before being identified while
 * landing GXInit.c/__GXInitGX.
 */
void GXSetDispCopyGamma(s32 gamma) {
    GX_SET_REG(__GXData->cpDisp, gamma, 23, 24);
}
