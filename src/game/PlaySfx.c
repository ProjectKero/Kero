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
 * Same StartSfxVoice target and same fixed
 * (0x7F, 0x40) constants as PlaySfx (game/InvokeMarkerCallbackE.c),
 * just under its own real name - PlayUISound's 1-arg `s32 soundId`
 * signature is already confirmed project-wide via its many callers
 * (MainMenuState, OptionsMenu, TitleScreenState,
 * OpPlayUISound,
 * KeroNatives_80026F00's
 * OpPlayUISoundAndShowLocalizedMessage).
 * StartSfxVoice's own
 * first parameter is therefore confirmed s32-wide - no clrlwi/extsb
 * truncation happens here at the call site, unlike what a genuine u16
 * parameter would force when passed an s32 argument.
 */
void PlayUISound(s32 soundId) {
    StartSfxVoice(soundId, 0x7f, 0x40);
}

/**
 * @note Address: 0x800CC5BC
 * @note Size: 0x24
 * @note Match: 100%
 *
 * A transparent forwarding wrapper, same shape as PlaySfxAtPositionA/B (both
 * parameters pass straight through untouched), but it calls
 * StartSfxVoice (LevelExitSoundCategoryThunks), which masks its 3
 * arguments to u16/u8/u8 and forwards them plus a fixed 0 to sndFXStartEx -
 * no position/float handling, unlike the PlaySfxAtPosition family. It is part
 * of the level-exit sound-category thunk cluster
 * (game/InvokeMarkerCallbackD.c and game/InvokeMarkerCallbackE.c also target
 * StartSfxVoice). `volume` is a plain byte value here, not a pointer. 2
 * direct `bl` callers (0x8002B58C, 0x80045B48).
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
 * Sibling of PlaySfxAtVolume
 * (game/PlaySfxAtVolume.c): same
 * StartSfxVoice target, but with the fixed/forwarded argument
 * roles swapped - here the middle argument is the fixed 0x7F flags
 * value (matching PlaySfxAtPositionA/B's flags8) and the caller's own
 * 2nd argument is forwarded straight through as the 3rd slot instead
 * of being replaced by a constant.
 */
void PlaySfxPanned(s32 sfxId, s32 pan) {
    StartSfxVoice(sfxId, 0x7f, pan);
}
