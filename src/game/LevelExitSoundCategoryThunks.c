#include <dolphin/types.h>
#include <musyx/musyx.h>
#include "game/LevelExitSoundCategoryThunks.h"

/* Function-call wrappers around MusyX's sndFXStartEx and sndFX* control
 * macros. */

/**
 * @note Address: 0x800CD3C8
 * @note Size: 0x30
 * @note Match: 100.00% (fuzzy)
 *
 * Retail-contiguous with game/ForwardToSndFXKeyOff.c's
 * ForwardToSndFXKeyOff (ends exactly where this starts) -
 * same level-exit sound-cleanup thunk cluster. Masks its args and
 * forwards to `sndFXStartEx`
 * (game/sndFXStartEx.c, now landed) with a
 * hardcoded 4th argument of 0. Kept on a local narrower (u16, u8, u8,
 * s32) extern rather than the real header's plain s32 signature -
 * switching to the shared header regresses this call site to 7 real
 * diffs (a real `clrlwi`-style narrowing this call site's own register
 * widths don't need), same convention as
 * game/ForwardToInvokeSoundFnWithCriticalSectionCategory0x40.c's own
 * documented reasoning for the sibling
 * ForwardToSndFXStartEx call there. Sole confirmed
 * caller: ForwardSwappedToInvokeSoundFnWithCriticalSection below.
 */
s32 ForwardToSndFXStartEx(s32 arg0, s32 arg1, s32 arg2) {
    return sndFXStartEx(arg0, arg1, arg2, 0);
}

/**
 * @note Address: 0x800CD3F8
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to sndFXCtrl with a hardcoded category id of
 * 0x5D.
 */
bool ForwardToSndFXChorus(SND_VOICEID vid, s32 chorus) {
    return sndFXChorus(vid, chorus);
}

/**
 * @note Address: 0x800CD424
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to sndFXCtrl with a hardcoded category id of
 * 0x5B.
 */
bool ForwardToSndFXReverb(SND_VOICEID vid, s32 reverb) {
    return sndFXReverb(vid, reverb);
}

/**
 * @note Address: 0x800CD450
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to sndFXCtrl14 with a hardcoded category id of
 * 0x1 and a 16-bit masked 2nd argument.
 */
bool ForwardToSndFXModulation(SND_VOICEID vid, s32 modulation) {
    return sndFXModulation(vid, modulation);
}

/**
 * @note Address: 0x800CD47C
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to sndFXCtrl14 with a hardcoded category id of
 * 0x80 and a 16-bit masked 2nd argument.
 */
bool ForwardToSndFXPitchBend(SND_VOICEID vid, s32 pitchBend) {
    return sndFXPitchBend(vid, pitchBend);
}

/**
 * @note Address: 0x800CD4A8
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to sndFXCtrl with a hardcoded category id of
 * 0x83 and an 8-bit masked 2nd argument.
 */
bool ForwardToSndFXSurroundPanning(SND_VOICEID vid, s32 surroundPanning) {
    return sndFXSurroundPanning(vid, surroundPanning);
}

/**
 * @note Address: 0x800CD4D4
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to sndFXCtrl with a hardcoded category id of
 * 0xA and an 8-bit masked 2nd argument.
 */
bool ForwardToSndFXPanning(SND_VOICEID vid, s32 panning) {
    return sndFXPanning(vid, panning);
}

/**
 * @note Address: 0x800CD500
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Forwards to sndFXCtrl with a hardcoded category id of
 * 0x7 and an 8-bit masked 2nd argument.
 */
bool ForwardToSndFXVolume(SND_VOICEID vid, s32 volume) {
    return sndFXVolume(vid, volume);
}
