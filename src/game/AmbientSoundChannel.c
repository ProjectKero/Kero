#include <dolphin/types.h>
#include "game/AmbientSoundChannel.h"
#include "game/AmbientSoundChannelState.h"
#include "game/MaybeAcquireSoundChannel.h"
#include "game/MaybeReleaseSoundChannel.h"
#include "game/MaybeSetSoundChannelVolume.h"

/* RESOLVED 2026-09-04: g_ambientSoundChannelState is a real 8-entry array
 * (see include/game/AmbientSoundChannelState.h for the full derivation via
 * disasm of MaybePlayAmbientTrack/StopAmbientTrack's real index math). Every
 * function in THIS file only ever touches fixed offsets 0/1/2 of slot [0]
 * (never indexed by a variable) - that's real, confirmed behavior, not an
 * unresolved ambiguity: slot [0]'s `phase`/`activeChannelPlus1`/
 * `requestedChannelPlus1` fields are dedicated "which physical channel is
 * the ambient bus currently driving" bookkeeping, independent of (but
 * co-resident with) slot [0]'s own `loadedTrackId` field the array-indexed
 * functions in game/AmbientSoundChannel_2.c use. */

/* Real global (.sbss, 1 byte) - countdown timer (ticks) for the fade-out
 * before MaybeReleaseSoundChannel actually runs. */
extern u8 g_ambientSoundFadeTimer[1];

/**
 * @note Address: 0x800CBA54
 * @note Size: 0xF0
 * @note Match: 100%
 *
 * One confirmed caller (MaybeInitVsSetupState) calls this directly.
 * game/UpdateAmbientSoundChannelAndMusicStream.c (MainLoop's own per-frame
 * driver) is a separate, textually-duplicated copy of this exact same
 * logic - not a caller of this function. Drives a single
 * persistent "ambient" sound channel through acquire -> (on a channel
 * change) fade-out -> release -> re-acquire, so switching requested
 * channels crossfades instead of cutting off abruptly.
 */
void MaybeUpdateAmbientSoundChannel(void) {
    AmbientSoundChannelState *state = &g_ambientSoundChannelState[0];

    switch (state->phase) {
    case 0:
        if (state->requestedChannelPlus1 != 0) {
            state->activeChannelPlus1 = state->requestedChannelPlus1;
            MaybeAcquireSoundChannel(state->requestedChannelPlus1 - 1);
            state->phase = 1;
        }
        break;
    case 1:
        if (state->activeChannelPlus1 != state->requestedChannelPlus1) {
            MaybeSetSoundChannelVolume(state->activeChannelPlus1 - 1, 0, 0x3E8);
            g_ambientSoundFadeTimer[0] = 0x1E;
            state->phase = 2;
        }
        break;
    case 2:
        if (g_ambientSoundFadeTimer[0] != 0) {
            g_ambientSoundFadeTimer[0] -= 1;
            break;
        }
        MaybeReleaseSoundChannel(state->activeChannelPlus1 - 1);
        state->activeChannelPlus1 = 0;
        state->phase = 0;
        break;
    }
}

/**
 * @note Address: 0x800CBB44
 * @note Size: 0x34
 * @note Match: 100%
 *
 * RENAMED 2026-09-10: was MaybeGetAmbientSoundChannel, but this is not a
 * getter at all - it forwards (pan, volume) straight through to
 * MaybeSetSoundChannelVolume for the ambient channel, discarding the
 * setter's return value at its only confirmed caller
 * (game/ActorEventHandlerCluster_80029FFC.c's OpForwardZeroTwoValues1, a
 * 0x30-byte trampoline). Testing whether this genuinely forwards 2 named
 * params to MaybeSetSoundChannelVolume (portable, well-formed C) rather
 * than relying on left-over caller-supplied r4/r5 through a narrower
 * declaration (which would be UB and non-portable) - both produce
 * identical PPC bytes for THIS function's own body, so only the
 * explicit-forwarding form is used here.
 */
s32 MaybeSetAmbientSoundChannelVolume(s32 unused, s32 pan, s32 volume) {
    return MaybeSetSoundChannelVolume(g_ambientSoundChannelState[0].activeChannelPlus1 - 1, pan, volume);
}

/**
 * @note Address: 0x800CBB78
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Setter: called with 0 by nearly every game state's exit handler to stop
 * this state's ambient channel request; the first parameter is dead in the
 * real function (loaded into r3 but never read) - kept only so callers
 * built against the old placeholder signature still link.
 */
void MaybeSetAmbientSoundChannel(s32 unused, s32 channelPlusOne) {
    g_ambientSoundChannelState[0].requestedChannelPlus1 = (s8) channelPlusOne;
}
