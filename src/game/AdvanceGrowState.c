#include <dolphin/types.h>

/**
 * @note Address: 0x8014003C
 * @note Size: 0x5C
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly,
 * including the bgelr/bltlr early-return chain). Only acts while
 * ctx's +0x0 state byte is 1 or 2: grows ctx->0x4 toward ctx->0x8 by
 * `delta`, clamping at the target; once it reaches the target, if
 * ctx->0x3 bit 0 is set, resets the state byte to 0. Real struct/field
 * names unconfirmed.
 */
void MaybeAdvanceGrowState(void *ctx, f32 delta) {
    u8 state = *(u8 *) ctx;

    if ((s32) state < 3 && (s32) state >= 1) {
        f32 cur = *(f32 *) ((u8 *) ctx + 4);

        if (cur < *(f32 *) ((u8 *) ctx + 8)) {
            *(f32 *) ((u8 *) ctx + 4) = cur + delta;
            if (*(f32 *) ((u8 *) ctx + 4) > *(f32 *) ((u8 *) ctx + 8)) {
                *(f32 *) ((u8 *) ctx + 4) = *(f32 *) ((u8 *) ctx + 8);
            }
        } else if (*(u8 *) ((u8 *) ctx + 3) & 1) {
            *(u8 *) ctx = 0;
        }
    }
}
