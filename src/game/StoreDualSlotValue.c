#include <dolphin/types.h>

/**
 * @note Address: 0x800BA818
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Writes `value` into whichever of 2 slots (+0x30/+0x34, both u32) is
 * still "empty" (0), and zeroes that slot's own s16 companion field
 * (+0x2C/+0x2E respectively) - a simple "first empty of 2" pending-value
 * store. 19 direct `bl` callers scattered across a wide address range
 * (0x800452C8 onward) - a generic, widely-used utility, not tied to any
 * one subsystem. Real struct/field names unconfirmed.
 */
void MaybeStoreDualSlotValue(void *ctx, u32 value) {
    u32 *slot = (u32 *) ctx;

    if (slot[0xC] != 0) {
        slot[0xD] = value;
        *(s16 *) ((u8 *) ctx + 0x2E) = 0;
        return;
    }
    slot[0xC] = value;
    *(s16 *) ((u8 *) ctx + 0x2C) = 0;
}
