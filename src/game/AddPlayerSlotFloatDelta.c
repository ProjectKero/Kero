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
 * game/AddPlayerSlotCounterDelta.c's own (see its comment): deferring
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
