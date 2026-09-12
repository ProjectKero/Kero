#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXTexture.h>

/**
 * @note Address: 0x800EDE8C
 * @note Size: 0x1C
 *
 * Real Dolphin SDK function (dolphin/gx/GXTexture.c) - sets the s/t wrap
 * mode 2-bit fields of a GXTexObjPriv's mode0 register word (bits
 * [0:1]=sWrap, bits [2:3]=tWrap), matching ac-decomp's real
 * GXInitTexObjWrapMode body (its ASSERTMSGLINE/CHECK_GXBEGIN calls are
 * compiled out under NDEBUG, matching this simplified 2-store body).
 *
 * TRUE 100% - found via m2c_sweep automated scan. The only fix needed
 * was writing the first bitfield store as `(sWrap & 3) | (mode0 & ~3)`
 * (operand order matching the SECOND store's natural
 * mask-then-shift-then-OR shape) instead of `(mode0 & ~3) | (sWrap &
 * 3)` - m2c's own operand order picked a differently (but logically
 * equivalent) rlwimi source/dest register pairing for this specific
 * rotate-by-0 case.
 */
void GXInitTexObjWrapMode(GXTexObj *obj, GXTexWrapMode sWrap, GXTexWrapMode tWrap) {
    GXTexObjPriv *pObj = (GXTexObjPriv *) obj;

    GX_SET_REG(pObj->mode0, sWrap, 30, 31);
    GX_SET_REG(pObj->mode0, tWrap, 28, 29);
}
