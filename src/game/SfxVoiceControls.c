#include "game/SfxVoiceControls.h"
#include "game/SoundSystem.h"
#include "musyx/musyx.h"

/**
 * @note Address: 0x800CBA50
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Real no-op stub - immediately follows the 7 ignore-args-tail-call
 * thunks above (retail-contiguous), no independent callers found here.
 * A DIFFERENT confirmed caller cluster exists too: game/
 * ForwardSoundParams3.c, ForwardSoundParams4, and game/
 * SpawnActorWithColor.c all call this exact symbol as their own
 * intentional no-op tail (see those files' own doc comments).
 */
void ConfigureSpawnedSfxActor(void *unused1, f32 unused2) {
}

/**
 * @note Address: 0x800CBA30
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Target of ForwardTwoValues7's OpSetSfxVolume: same
 * shape, target SetSfxVoiceVolume.
 */
void SetSfxVolume(SND_VOICEID vid, s32 value) {
    SetSfxVoiceVolume(vid, value);
}

/**
 * @note Address: 0x800CBA10
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Target of ForwardTwoValues8's OpSetSfxPanning: same
 * shape, target SetSfxVoicePanning.
 */
void SetSfxPanning(SND_VOICEID vid, s32 value) {
    SetSfxVoicePanning(vid, value);
}

/**
 * @note Address: 0x800CB9F0
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Target of ForwardTwoValues9's OpSetSfxSurroundPanning: same
 * shape, target SetSfxVoiceSurroundPanning.
 */
void SetSfxSurroundPanning(SND_VOICEID vid, s32 value) {
    SetSfxVoiceSurroundPanning(vid, value);
}

/**
 * @note Address: 0x800CB9D0
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Target of ForwardTwoValues10's OpSetSfxPitchBend: same
 * shape, target SetSfxVoicePitchBend.
 */
void SetSfxPitchBend(SND_VOICEID vid, s32 value) {
    SetSfxVoicePitchBend(vid, value);
}

/**
 * @note Address: 0x800CB9B0
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Target of ForwardTwoValues11's OpSetSfxModulation: same
 * shape, target SetSfxVoiceModulation.
 */
void SetSfxModulation(SND_VOICEID vid, s32 value) {
    SetSfxVoiceModulation(vid, value);
}

/**
 * @note Address: 0x800CB990
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Target of ForwardTwoValues12's OpSetSfxReverb: same
 * forward-both-args shape as SetSfxChorus above, target
 * SetSfxVoiceReverb.
 */
void SetSfxReverb(SND_VOICEID vid, s32 value) {
    SetSfxVoiceReverb(vid, value);
}

/* Each thunk below genuinely forwards its own 2 real arguments straight
 * through to its own real target (see include/game/
 * LevelExitSoundCategoryThunks.h) - real caller confirmed in
 * KeroNatives_8002AE94. */

/**
 * @note Address: 0x800CB970
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Target of ForwardTwoValues13's OpSetSfxChorus: forwards
 * both incoming argSlot values straight through to
 * SetSfxVoiceChorus's own real 2-arg signature.
 */
void SetSfxChorus(SND_VOICEID vid, s32 value) {
    SetSfxVoiceChorus(vid, value);
}
