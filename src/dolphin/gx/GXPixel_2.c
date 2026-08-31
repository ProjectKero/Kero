#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>

/* GX_SET_REG (GXFifo.h) expands through __rlwimi - a plain extern with this
 * exact name is what makes MWCC recognize it as a builtin (see GXInit.c). */
extern int __rlwimi(int, int, int, int, int);

/**
 * @note Address: 0x800EF8EC
 * @note Size: 0x34
 *
 * True 100% - matches pikmin2's real GXPixel.c GXSetZCompLoc exactly. Own
 * file since it isn't address-contiguous with GXPixel.c's
 * GXSetColorUpdate/GXSetAlphaUpdate (see kero_dvd_recovery memory for the
 * same class of split).
 */
void GXSetZCompLoc(u8 beforeTex) {
    GX_SET_REG(__GXData->peCtrl, beforeTex, 25, 25);
    GX_BP_LOAD_REG(__GXData->peCtrl);
    __GXData->bpSentNot = 0;
}
