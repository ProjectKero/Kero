#include <dolphin/types.h>
#include "game/LevelExitDebugFlagAndSoundThunks.h"
#include "game/ForwardToSndFXKeyOff.h"
#include "game/SetDebugFlagByte0x4.h"
#include "game/LevelExitSoundCategoryThunks.h"


/**
 * @note Address: 0x800CC500
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Transparent void(void) forwarder to SetDebugFlagByte0x4.
 * Callers are ExitLevelState (game/LevelStateExit.c) and
 * game/SoundTestState.c.
 */
void ForwardToSetDebugFlagByte0x4(void) {
    SetDebugFlagByte0x4();
}

/**
 * @note Address: 0x800CC520
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Retail-contiguous sibling of ForwardToSetDebugFlagByte0x4 above: transparent
 * void(void) forwarder to ForwardToSndFXKeyOff
 * (game/ForwardToSndFXKeyOff.c).
 */
BOOL AlsoForwardToSndFXKeyOff(SND_VOICEID vid) {
    return ForwardToSndFXKeyOff(vid);
}

/**
 * @note Address: 0x800CC540
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Retail-contiguous sibling of AlsoForwardToSndFXKeyOff above: forwards to
 * ForwardToSndFXStartEx (game/LevelExitSoundCategoryThunks.c) with its last
 * two arguments swapped.
 */
s32 ForwardSwappedToInvokeSoundFnWithCriticalSection(s32 arg0, s32 argA, s32 argB) {
    return ForwardToSndFXStartEx(arg0, argB, argA);
}
