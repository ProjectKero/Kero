#include <dolphin/types.h>

/**
 * @note Address: 0x8000FF00
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Sets ctx+0x1D to 1 if `mode` is non-zero, else 2. 14 direct `bl`
 * callers found, none yet identified - a widely used small setter.
 * Real struct/field names unconfirmed.
 */
void MaybeSetSlotModeFlag(void *ctx, s32 mode) {
    if (mode != 0) {
        *(s8 *) ((u8 *) ctx + 0x1D) = 1;
        return;
    }
    *(s8 *) ((u8 *) ctx + 0x1D) = 2;
}
