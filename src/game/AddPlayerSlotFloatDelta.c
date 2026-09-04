#include <dolphin/types.h>
#include <game/GameState.h>

/**
 * @note Address: 0x800069F4
 * @note Size: 0x3C
 *
 * If `index` is outside `[0, 2)`, returns without effect. Otherwise
 * finds the current player's own slot (same `g_levelData + playerIdx*
 * 0xA0 + 0x14` addressing as game/OpDispatchLevelDataField.c) and adds `delta` to a
 * 2-element float array at slot+0x90, selected by `index`. Real field
 * name beyond the confirmed offset is unconfirmed.
 *
 * TRUE 100% (raw_bytes_match: IDENTICAL). Was a 5/60-byte
 * slot-computation scheduling gap, same class/fix as
 * AddPlayerSlotCounterDelta's own (see its comment): deferring
 * the `+0x14` constant into the final pointer expression
 * (`level + mul + 0x14`) instead of pre-folding it into a separate
 * `off` local reproduces retail's real mulli/addi/add-level evaluation
 * order exactly.
 */
void AddPlayerSlotFloatDelta(s32 index, f32 delta) {
    u8 *level = (u8 *) g_levelData;
    s32 mul = *(u8 *) (level + 0xE) * 0xA0;
    u8 *slot = level + mul + 0x14;
    u8 *p;

    if (index >= 2) {
        return;
    }
    if (index < 0) {
        return;
    }

    p = slot + index * 4;
    *(f32 *) (p + 0x90) = *(f32 *) (p + 0x90) + delta;
}

/**
 * @note Address: 0x80006A30
 * @note Size: 0x4C
 *
 * If `index` is outside `[0, 3)`, returns without effect. Otherwise
 * finds the current player's own slot (same `g_levelData + playerIdx*
 * 0xA0 + 0x14` addressing as AddPlayerSlotFloatDelta above/
 * OpDispatchLevelDataField.c) and adds `delta` to a 3-element s16 array
 * at slot+0x98, selected by `index` - but only if the sum wouldn't
 * exceed 65535 (silently drops the add otherwise, no clamping). Real
 * field name beyond the confirmed offset is unconfirmed.
 *
 * TRUE 100% (raw_bytes_match: IDENTICAL). Was a 5/76-byte
 * slot-computation scheduling gap (same class as AddPlayerSlotFloatDelta's
 * own documented one): grouping the `*0xA0 + 0x14` into one `off` local
 * before adding `level` made MWCC fuse `level`'s add in EARLIER than the
 * `+0x14` (mulli/add-level/addi), while retail computes the byte*0xA0
 * product, adds the +0x14 constant, and ONLY THEN adds `level`
 * (mulli/addi/add-level) - deferring the `+0x14` to the final pointer
 * expression (`level + mul + 0x14`, not pre-folded into a separate `off`
 * local) reproduces that exact evaluation order.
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

/**
 * @note Address: 0x80006A7C
 * @note Size: 0x28
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * If g_levelData's pending-event-id field (+0x29C) equals `id`, clears
 * it to -1 (the "none pending" sentinel) and returns 1; otherwise leaves
 * it alone and returns 0. Only one direct `bl` caller found (0x80022228,
 * called with the literal id 9), itself not yet identified. Real
 * field/struct name unconfirmed.
 */
s32 MaybeCancelPendingLevelEventId(s32 id) {
    if (*(s32 *) ((u8 *) g_levelData + 0x29C) == id) {
        *(s32 *) ((u8 *) g_levelData + 0x29C) = -1;
        return 1;
    }
    return 0;
}
