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
 * caller found, fn_8002A290, a 0x30-byte trampoline whose own purpose is
 * not yet identified, so the real intent is still unclear). Confirmed via
 * disasm: this tail-calls MaybeSetSoundChannelVolume with only the channel
 * argument set (r4/r5 left as whatever was already there on entry) and
 * returns whatever that call leaves in r3 - i.e. the real source called it
 * through a declaration that didn't yet know about the 2 extra parameters
 * (see the local declaration below), unlike MaybeUpdateAmbientSoundChannel's
 * own correctly-3-argument call further down in this same file. A genuine
 * mismatched-prototype quirk in retail itself, not an m2c artifact. */
s32 MaybeGetAmbientSoundChannel(void) {
    extern s32 MaybeSetSoundChannelVolume(s32 channel);

    return MaybeSetSoundChannelVolume((s8) g_ambientSoundChannelState[1] - 1);
}

/* Setter: called with 0 by nearly every game state's exit handler to stop
 * this state's ambient channel request; the first parameter is dead in the
 * real function (loaded into r3 but never read) - kept only so callers
 * built against the old placeholder signature still link. */
void MaybeSetAmbientSoundChannel(s32 unused, s32 channelPlusOne) {
    g_ambientSoundChannelState[2] = (u8) channelPlusOne;
}
