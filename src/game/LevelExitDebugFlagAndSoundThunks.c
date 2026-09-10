#include <dolphin/types.h>
#include "game/ForwardVoidCallToFn8010A114.h"
#include "game/SetDebugFlagByte0x4.h"
#include "game/LevelExitSoundCategoryThunks.h"


/**
 * @note Address: 0x800CC500
 * @note Size: 0x20
 *
 * Transparent void(void) forwarder to the confirmed
 * MaybeSetDebugFlagByte0x4. Confirmed callers are
 * ExitLevelState (game/LevelStateExit.c) and game/SoundTestState.c.
 * True 100%. Graduated out of the sweep pile.
 */
void Thunk_800CC500(void) {
    MaybeSetDebugFlagByte0x4();
}

/**
 * @note Address: 0x800CC520
 * @note Size: 0x20
 *
 * Retail-contiguous sibling of Thunk_800CC500 above: transparent
 * void(void) forwarder to Thunk_800CD3A8 (game/ForwardVoidCallToFn8010A114.c).
 * No confirmed caller found yet. True 100%.
 */
void Thunk_800CC520(void) {
    Thunk_800CD3A8();
}

/**
 * @note Address: 0x800CC540
 * @note Size: 0x2C
 *
 * Retail-contiguous sibling of Thunk_800CC520 above: forwards to
 * Thunk_800CD3C8 (game/LevelExitSoundCategoryThunks.c) with its last two
 * arguments swapped. No confirmed caller found yet. True 100%.
 */
s32 Thunk_800CC540(s32 arg0, s32 argA, s32 argB) {
    return Thunk_800CD3C8(arg0, argB, argA);
}
