#include <dolphin/types.h>

/**
 * @note Address: 0x80094F14
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape (and struct-field offsets) to
 * MaybeTryClaimFlaggedSlot (0x800901D0, see game/TryClaimFlaggedSlot.c), just
 * at a different address, so likely the same source pattern instantiated for
 * a different struct/table rather than a true "sibling" function.
 */
s32 MaybeTryClaimFlaggedSlot2(void *ctx) {
    u8 *slot = (u8 *) ctx;

    if (slot[2] == 0) {
        slot[2] = 1;
        slot[0xE] = 0;
        return 0xA;
    }
    return -1;
}
