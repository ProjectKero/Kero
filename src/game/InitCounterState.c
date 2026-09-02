#include <dolphin/types.h>

/**
 * @note Address: 0x8012D4F8
 * @note Size: 0x54
 *
 * Confirmed via ground-truth disasm (matches m2c's translation, modulo
 * m2c losing memset's first arg since r3 is left unchanged from entry
 * - real call is memset(ctx, 0, 0x28)). Zeroes a 0x28-byte struct then
 * sets a handful of small flag/counter fields to their initial values.
 * Real struct/field names unconfirmed.
 */
void MaybeInitCounterState(void *ctx) {
    memset(ctx, 0, 0x28);
    *(s8 *) ((u8 *) ctx + 0xE) = 0;
    *(s8 *) ((u8 *) ctx + 0xD) = 0;
    *(s8 *) ((u8 *) ctx + 0xF) = 1;
    *(s8 *) ((u8 *) ctx + 0x10) = 1;
    *(s8 *) ((u8 *) ctx + 0x11) = 1;
    *(s8 *) ((u8 *) ctx + 0x12) = 1;
}
