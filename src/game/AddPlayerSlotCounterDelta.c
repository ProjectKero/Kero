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
 * field name beyond the confirmed offset is unconfirmed. NonMatching,
 * 5/76 bytes: same slot-computation register-scheduling residual as
 * game/AddPlayerSlotFloatDelta.c (which register carries `level` vs
 * the final `slot` pointer) - everything past that point confirmed
 * correct via full instruction diff.
 */
void AddPlayerSlotCounterDelta(s32 index, s32 delta) {
    u8 *level = (u8 *) g_levelData;
    s32 off = *(u8 *) (level + 0xE) * 0xA0 + 0x14;
    u8 *slot = off + level;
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
