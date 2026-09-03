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
 * name beyond the confirmed offset is unconfirmed. NonMatching, 5/60
 * bytes: control flow and the array-index addressing (fixed the
 * `lfs`-vs-`lfsx` gap by computing the index offset as its own pointer
 * before folding in the constant 0x90) both confirmed correct via full
 * instruction diff - the sole remaining residual is which register
 * carries `level` vs the final `slot` pointer during the offset
 * computation (retail keeps them in separate registers combined by one
 * final `add`; tried splitting the offset calc into its own local, no
 * effect on the ordering) - pure scheduling noise.
 */
void AddPlayerSlotFloatDelta(s32 index, f32 delta) {
    u8 *level = (u8 *) g_levelData;
    s32 off = *(u8 *) (level + 0xE) * 0xA0 + 0x14;
    u8 *slot = off + level;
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
