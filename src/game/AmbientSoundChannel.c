#include <dolphin/types.h>
#include "game/AmbientSoundChannel.h"

extern s32 MaybeAcquireSoundChannel(s32 channel);
extern void MaybeReleaseSoundChannel(s32 channel);
extern void MaybeSetSoundChannelVolume(s32 channel, s32 pan, s32 volume);

/* Real global (.bss, size 0x40 - most of it unused by this cluster, only the
 * first 3 bytes are referenced from any landed code so far):
 *   [0] phase: 0=idle, 1=channel active, 2=fading out before release
 *   [1] activeChannel+1 (0 = none)
 *   [2] requestedChannel+1 (0 = "stop"), written by MaybeSetAmbientSoundChannel */
extern u8 g_ambientSoundChannelState[0x40];

/* Real global (.sbss, 1 byte) - countdown timer (ticks) for the fade-out
 * before MaybeReleaseSoundChannel actually runs. */
extern u8 g_ambientSoundFadeTimer[1];

/* One confirmed caller (MaybeInitVsSetupState) calls this directly; likely
 * also driven per-frame through a callback table elsewhere (not yet found -
 * only direct `bl` callers are visible to a static scan). Drives a single
 * persistent "ambient" sound channel through acquire -> (on a channel
 * change) fade-out -> release -> re-acquire, so switching requested
 * channels crossfades instead of cutting off abruptly. */
void MaybeUpdateAmbientSoundChannel(void) {
    u8 *state = g_ambientSoundChannelState;

    switch ((s8) state[0]) {
    case 0:
        if ((s8) state[2] != 0) {
            state[1] = state[2];
            MaybeAcquireSoundChannel((s8) state[2] - 1);
            state[0] = 1;
        }
        break;
    case 1:
        if ((s8) state[1] != (s8) state[2]) {
            MaybeSetSoundChannelVolume((s8) state[1] - 1, 0, 0x3E8);
            g_ambientSoundFadeTimer[0] = 0x1E;
            state[0] = 2;
        }
        break;
    case 2:
        if (g_ambientSoundFadeTimer[0] != 0) {
            g_ambientSoundFadeTimer[0] -= 1;
            break;
        }
        MaybeReleaseSoundChannel((s8) state[1] - 1);
        state[1] = 0;
        state[0] = 0;
        break;
    }
}

/* NOT a plain getter, despite the name (kept for now - only one direct
 * caller found, game/ForwardZeroTwoValues1.c, a 0x30-byte trampoline
 * whose own purpose is not yet identified). Testing whether this
 * genuinely forwards 2 named params to MaybeSetSoundChannelVolume
 * (portable, well-formed C) rather than relying on left-over
 * caller-supplied r4/r5 through a narrower declaration (which would be
 * UB and non-portable) - both produce identical PPC bytes for THIS
 * function's own body, so only the explicit-forwarding form is used
 * here. */
s32 MaybeGetAmbientSoundChannel(s32 unused, s32 pan, s32 volume) {
    extern s32 MaybeSetSoundChannelVolume(s32 channel, s32 pan, s32 volume);

    return MaybeSetSoundChannelVolume((s8) g_ambientSoundChannelState[1] - 1, pan, volume);
}

/* Setter: called with 0 by nearly every game state's exit handler to stop
 * this state's ambient channel request; the first parameter is dead in the
 * real function (loaded into r3 but never read) - kept only so callers
 * built against the old placeholder signature still link. */
void MaybeSetAmbientSoundChannel(s32 unused, s32 channelPlusOne) {
    g_ambientSoundChannelState[2] = (u8) channelPlusOne;
}
