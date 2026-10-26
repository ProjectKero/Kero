#include "game/SoundSystem.h"
#include "game/PlayUISound.h"
#include "musyx/musyx.h"
#include "game/PlaySfxAtVolume.h"
#include "game/InvokeMarkerCallbackE.h"
#include "game/InvokeMarkerCallbackD.h"

/**
 * @note Address: 0x800CC5E0
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Plays menu/UI sound `soundId` at full volume, centered - the same call
 * as PlaySfx, without returning the voice. Used by the menus (MainMenuState,
 * OptionsMenu, TitleScreenState) and the scripts (OpPlayUISound).
 */
void PlayUISound(s32 soundId) {
    StartSfxVoice(soundId, 0x7f, 0x40);
}

/**
 * @note Address: 0x800CC5BC
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Plays sound effect `sfxId` at `volume` (0-0x7F), centered, through
 * StartSfxVoice, which masks its 3 arguments to u16/u8/u8 and forwards
 * them plus a fixed 0 to sndFXStartEx - no position handling, unlike the
 * PlaySfxAtPosition family.
 */
void PlaySfxAtVolume(s32 sfxId, s32 volume) {
    StartSfxVoice(sfxId, volume, 0x40);
}

/**
 * @note Address: 0x800CC594
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Plays sound effect `sfxId` at full volume, centered, and returns its
 * voice (StartSfxVoice).
 */
s32 PlaySfx(s32 sfxId) {
    return StartSfxVoice(sfxId, 0x7f, 0x40);
}

/**
 * @note Address: 0x800CC56C
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Plays sound effect `sfxId` at full volume, panned to `pan` (0x40 is
 * centered) - PlaySfxAtVolume's counterpart for pan.
 */
void PlaySfxPanned(s32 sfxId, s32 pan) {
    StartSfxVoice(sfxId, 0x7f, pan);
}
