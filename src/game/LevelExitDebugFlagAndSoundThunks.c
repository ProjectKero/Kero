#include <dolphin/types.h>

#include "game/LevelExitDebugFlagAndSoundThunks.h"
#include "game/SoundSystem.h"
#include "musyx/musyx.h"

/**
 * @note Address: 0x800CC540
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Forwards to StartSfxVoice (LevelExitSoundCategoryThunks) with its last
 * two arguments swapped.
 */
s32 PlaySfxPannedAtVolume(s32 sfxId, s32 pan, s32 volume) {
    return StartSfxVoice(sfxId, volume, pan);
}

/**
 * @note Address: 0x800CC520
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Stops voice `vid` (forwards to StopSfxVoice).
 */
BOOL StopSfx(SND_VOICEID vid) {
    return StopSfxVoice(vid);
}

/**
 * @note Address: 0x800CC500
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Stops the music stream (forwards to CancelMusicStream).
 * Callers are ExitLevelState (LevelStateExit) and
 * SoundTestState.
 */
void StopMusicStream(void) {
    CancelMusicStream();
}
