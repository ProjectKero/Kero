#include <dolphin/types.h>
#include <game/GameState.h>

/**
 * @note Address: 0x80006A30
 * @note Size: 0x4C
 *
 * If `index` is outside `[0, 3)`, returns without effect. Otherwise
 * finds the current player's own slot (same `g_levelData + playerIdx*
 * 0xA0 + 0x14` addressing as game/AddPlayerSlotFloatDelta.c/
 * OpDispatchLevelDataField.c) and adds `delta` to a 3-element s16 array
 * at slot+0x98, selected by `index` - but only if the sum wouldn't
 * exceed 65535 (silently drops the add otherwise, no clamping). Real
 * field name beyond the confirmed offset is unconfirmed.
 *
 * TRUE 100% (raw_bytes_match: IDENTICAL). Was a 5/76-byte
 * slot-computation scheduling gap (same class as
 * game/AddPlayerSlotFloatDelta.c's own documented one): grouping the
 * `*0xA0 + 0x14` into one `off` local before adding `level` made MWCC
 * fuse `level`'s add in EARLIER than the `+0x14` (mulli/add-level/addi),
 * while retail computes the byte*0xA0 product, adds the +0x14 constant,
 * and ONLY THEN adds `level` (mulli/addi/add-level) - deferring the
 * `+0x14` to the final pointer expression (`level + mul + 0x14`, not
 * pre-folded into a separate `off` local) reproduces that exact
 * evaluation order.
 */
void AddPlayerSlotCounterDelta(s32 index, s32 delta) {
    u8 *level = (u8 *) g_levelData;
    s32 mul = *(u8 *) (level + 0xE) * 0xA0;
    u8 *slot = level + mul + 0x14;
    u8 *p;
    s32 sum;

    if (index >= 3) {
        return;
    }
    if (index < 0) {
        return;
    }

    p = slot + index * 2;
    sum = *(s16 *) (p + 0x98) + delta;
    if (sum > 0xFFFF) {
        return;
    }
    *(s16 *) (p + 0x98) = (s16) sum;
}
