#include <dolphin/types.h>
#include "game/ForwardTwoValuesHandlerCluster_800CB970.h"
#include "game/LevelExitSoundCategoryThunks.h"

/* Each thunk below genuinely forwards its own 2 real arguments straight
 * through to its own real target (see include/game/
 * LevelExitSoundCategoryThunks.h) - real caller confirmed in
 * game/ActorEventHandlerCluster_8002AE94.c. */

/**
 * @note Address: 0x800CB970
 * @note Size: 0x20
 * @note Match: 100.00% (fuzzy)
 *
 * Target of game/ForwardTwoValues13.c's OpSetSfxChorus: forwards
 * both incoming argSlot values straight through to
 * ForwardToSndFXChorus's own real 2-arg signature.
 */
void ForwardTwoArgsToSndFXChorus(SND_VOICEID vid, s32 value) {
    ForwardToSndFXChorus(vid, value);
}

/**
 * @note Address: 0x800CB990
 * @note Size: 0x20
 * @note Match: 100.00% (fuzzy)
 *
 * Target of game/ForwardTwoValues12.c's OpSetSfxReverb: same
 * forward-both-args shape as ForwardTwoArgsToSndFXChorus above, target
 * ForwardToSndFXReverb.
 */
void ForwardTwoArgsToSndFXReverb(SND_VOICEID vid, s32 value) {
    ForwardToSndFXReverb(vid, value);
}

/**
 * @note Address: 0x800CB9B0
 * @note Size: 0x20
 * @note Match: 100.00% (fuzzy)
 *
 * Target of game/ForwardTwoValues11.c's OpSetSfxModulation: same
 * shape, target ForwardToSndFXModulation.
 */
void ForwardTwoArgsToSndFXModulation(SND_VOICEID vid, s32 value) {
    ForwardToSndFXModulation(vid, value);
}

/**
 * @note Address: 0x800CB9D0
 * @note Size: 0x20
 * @note Match: 100.00% (fuzzy)
 *
 * Target of game/ForwardTwoValues10.c's OpSetSfxPitchBend: same
 * shape, target ForwardToSndFXPitchBend.
 */
void ForwardTwoArgsToSndFXPitchBend(SND_VOICEID vid, s32 value) {
    ForwardToSndFXPitchBend(vid, value);
}

/**
 * @note Address: 0x800CB9F0
 * @note Size: 0x20
 * @note Match: 100.00% (fuzzy)
 *
 * Target of game/ForwardTwoValues9.c's OpSetSfxSurroundPanning: same
 * shape, target ForwardToSndFXSurroundPanning.
 */
void ForwardTwoArgsToSndFXSurroundPanning(SND_VOICEID vid, s32 value) {
    ForwardToSndFXSurroundPanning(vid, value);
}

/**
 * @note Address: 0x800CBA10
 * @note Size: 0x20
 * @note Match: 100.00% (fuzzy)
 *
 * Target of game/ForwardTwoValues8.c's OpSetSfxPanning: same
 * shape, target ForwardToSndFXPanning.
 */
void ForwardTwoArgsToSndFXPanning(SND_VOICEID vid, s32 value) {
    ForwardToSndFXPanning(vid, value);
}

/**
 * @note Address: 0x800CBA30
 * @note Size: 0x20
 * @note Match: 100.00% (fuzzy)
 *
 * Target of game/ForwardTwoValues7.c's OpSetSfxVolume: same
 * shape, target ForwardToSndFXVolume.
 */
void ForwardTwoArgsToSndFXVolume(SND_VOICEID vid, s32 value) {
    ForwardToSndFXVolume(vid, value);
}

/**
 * @note Address: 0x800CBA50
 * @note Size: 0x20
 * @note Match: 100.00% (fuzzy)
 *
 * Real no-op stub - immediately follows the 7 ignore-args-tail-call
 * thunks above (retail-contiguous), no independent callers found here.
 * A DIFFERENT confirmed caller cluster exists too: game/
 * ForwardSoundParams3.c, game/ForwardSoundParams4.c, and game/
 * SpawnActorWithColor.c all call this exact symbol as their own
 * intentional no-op tail (see those files' own doc comments). True
 * 100%. Graduated out of the sweep pile.
 */
void ConfigureSpawnedSfxActor(void *a, f32 b) {
}
