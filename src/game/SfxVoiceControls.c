#include "game/SfxVoiceControls.h"
#include "game/Actor.h"
#include "game/SoundSystem.h"
#include "musyx/musyx.h"

/**
 * @note Address: 0x800CBA50
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Does nothing. ForwardSoundParams3, ForwardSoundParams4 and
 * SpawnActorWithColor call it as their tail.
 */
void ConfigureSpawnedSfxActor(Actor *unused1, f32 unused2) {
}

/**
 * @note Address: 0x800CBA30
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Called by OpSetSfxVolume; forwards both arguments to SetSfxVoiceVolume.
 */
void SetSfxVolume(SND_VOICEID vid, s32 value) {
    SetSfxVoiceVolume(vid, value);
}

/**
 * @note Address: 0x800CBA10
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Called by OpSetSfxPanning; forwards both arguments to SetSfxVoicePanning.
 */
void SetSfxPanning(SND_VOICEID vid, s32 value) {
    SetSfxVoicePanning(vid, value);
}

/**
 * @note Address: 0x800CB9F0
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Called by OpSetSfxSurroundPanning; forwards both arguments to
 * SetSfxVoiceSurroundPanning.
 */
void SetSfxSurroundPanning(SND_VOICEID vid, s32 value) {
    SetSfxVoiceSurroundPanning(vid, value);
}

/**
 * @note Address: 0x800CB9D0
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Called by OpSetSfxPitchBend; forwards both arguments to
 * SetSfxVoicePitchBend.
 */
void SetSfxPitchBend(SND_VOICEID vid, s32 value) {
    SetSfxVoicePitchBend(vid, value);
}

/**
 * @note Address: 0x800CB9B0
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Called by OpSetSfxModulation; forwards both arguments to
 * SetSfxVoiceModulation.
 */
void SetSfxModulation(SND_VOICEID vid, s32 value) {
    SetSfxVoiceModulation(vid, value);
}

/**
 * @note Address: 0x800CB990
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Called by OpSetSfxReverb; forwards both arguments to SetSfxVoiceReverb.
 */
void SetSfxReverb(SND_VOICEID vid, s32 value) {
    SetSfxVoiceReverb(vid, value);
}

/**
 * @note Address: 0x800CB970
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Called by OpSetSfxChorus; forwards both arguments to SetSfxVoiceChorus.
 */
void SetSfxChorus(SND_VOICEID vid, s32 value) {
    SetSfxVoiceChorus(vid, value);
}
