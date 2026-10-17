#include <dolphin/types.h>

#include "game/LevelExitDebugFlagAndSoundThunks.h"
#include "game/SoundSystem.h"
#include "musyx/musyx.h"

/**
 * @note Address: 0x800CC540
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Retail-contiguous sibling of StopSfx above: forwards to
 * StartSfxVoice (LevelExitSoundCategoryThunks) with its last
 * two arguments swapped.
 */
s32 PlaySfxPannedAtVolume(s32 arg0, s32 argA, s32 argB) {
    return StartSfxVoice(arg0, argB, argA);
}

/**
 * @note Address: 0x800CC520
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Retail-contiguous sibling of StopMusicStream above: transparent
 * void(void) forwarder to StopSfxVoice
 * (StopSfxVoice).
 */
BOOL StopSfx(SND_VOICEID vid) {
    return StopSfxVoice(vid);
}

/**
 * @note Address: 0x800CC500
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Transparent void(void) forwarder to CancelMusicStream.
 * Callers are ExitLevelState (LevelStateExit) and
 * SoundTestState.
 */
void StopMusicStream(void) {
    CancelMusicStream();
}
