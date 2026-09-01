#include <dolphin/types.h>
#include <dolphin/gx/GXFifo.h>
#include <dolphin/gx/GXPerf.h>

/**
 * @note Address: 0x800F08A0
 * @note Size: 0x10
 *
 * True 100% - real body is GX_SET_CP_REG(2, 4), matching pikmin2's
 * GXPerf.c exactly. Was an unconfirmed sweep placeholder (fn_800F08A0, raw
 * M2C_FIELD offset access) before being identified while landing
 * GXInit.c/__GXInitGX.
 */
void GXClearGPMetric(void) {
    GX_SET_CP_REG(2, 4);
}
