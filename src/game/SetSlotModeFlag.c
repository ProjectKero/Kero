#include <dolphin/types.h>

/**
 * @note Address: 0x8000FF00
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Sets ctx+0x1D to 1 if `mode` is non-zero, else 2.
 */
void MaybeSetSlotModeFlag(void *ctx, s32 mode) {
    if (mode != 0) {
        *(s8 *) ((u8 *) ctx + 0x1D) = 1;
        return;
    }
    *(s8 *) ((u8 *) ctx + 0x1D) = 2;
}
