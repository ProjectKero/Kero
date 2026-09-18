#include <dolphin/types.h>

/**
 * @note Address: 0x800901D0
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (byte load/compare at +2, matching
 * m2c's translation exactly). One-shot "claim" helper: if the byte flag
 * at +2 is still 0, sets it to 1, clears the byte at +0xE, and returns
 * 0xA (claimed); otherwise returns -1 (already claimed). No direct `bl`
 * callers found anywhere in the binary - likely referenced only through
 * a function-pointer table, same pattern seen elsewhere in this project
 * (e.g. OpForwardActorPoolValue). Real struct/caller context
 * unconfirmed.
 */
s32 MaybeTryClaimFlaggedSlot(void *ctx) {
    u8 *slot = (u8 *) ctx;

    if (slot[2] == 0) {
        slot[2] = 1;
        slot[0xE] = 0;
        return 0xA;
    }
    return -1;
}
