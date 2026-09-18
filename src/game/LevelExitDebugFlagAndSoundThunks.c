#include <dolphin/types.h>
#include "game/ForwardToMaybeSafeCallFn80109248.h"
#include "game/SetDebugFlagByte0x4.h"
#include "game/LevelExitSoundCategoryThunks.h"


/**
 * @note Address: 0x800CC500
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Transparent void(void) forwarder to MaybeSetDebugFlagByte0x4.
 * Callers are ExitLevelState (game/LevelStateExit.c) and
 * game/SoundTestState.c.
 */
void ForwardToMaybeSetDebugFlagByte0x4(void) {
    MaybeSetDebugFlagByte0x4();
}

/**
 * @note Address: 0x800CC520
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Retail-contiguous sibling of ForwardToMaybeSetDebugFlagByte0x4 above: transparent
 * void(void) forwarder to ForwardToMaybeSafeCallFn80109248
 * (game/ForwardToMaybeSafeCallFn80109248.c).
 */
void AlsoForwardToMaybeSafeCallFn80109248(void) {
    ForwardToMaybeSafeCallFn80109248();
}

/**
 * @note Address: 0x800CC540
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Retail-contiguous sibling of AlsoForwardToMaybeSafeCallFn80109248 above: forwards to
 * ForwardToInvokeSoundFnWithCriticalSection (game/LevelExitSoundCategoryThunks.c) with its last
 * two arguments swapped.
 */
s32 ForwardSwappedToInvokeSoundFnWithCriticalSection(s32 arg0, s32 argA, s32 argB) {
    return ForwardToInvokeSoundFnWithCriticalSection(arg0, argB, argA);
}
