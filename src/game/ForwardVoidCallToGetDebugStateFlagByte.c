#include <dolphin/types.h>

extern u8 MaybeGetDebugStateFlagByte(void);

/**
 * @note Address: 0x800CD004
 * @note Size: 0x20
 *
 * Transparent forwarder to the confirmed MaybeGetDebugStateFlagByte
 * (game/GetDebugStateFlagByte.c), discarding its return value. No
 * confirmed caller found yet. True 100%. Graduated out of the sweep
 * pile.
 */
void Thunk_800CD004(void) {
    MaybeGetDebugStateFlagByte();
}

/**
 * @note Address: 0x800CD024
 * @note Size: 0x4
 *
 * Retail-contiguous sibling of Thunk_800CD004 above: a real no-op
 * stub, ignoring its own argument. Confirmed caller is
 * game/LevelStateUpdate.c, which calls this with a constant 0
 * argument. True 100%.
 */
void Nop_800CD024(void) {
}
