#include <dolphin/types.h>
#include "game/AmbientSoundChannelState.h"
#include "game/MaybeAcquireSoundChannel.h"
#include "game/MaybeReleaseSoundChannel.h"
#include "game/MaybeSetSoundChannelVolume.h"
#include "game/MaybeUpdateMusicStreamState.h"

extern u8 g_ambientSoundFadeTimer[1];

/**
 * @note Address: 0x800CBC44
 * @note Size: 0xF4
 * @note Match: 100%
 *
 * Called once per frame from MainLoop.c. Drives the SAME single
 * persistent ambient-channel crossfade state machine as the standalone
 * game/AmbientSoundChannel.c:MaybeUpdateAmbientSoundChannel (identical
 * acquire -> fade-out -> release -> re-acquire logic against the same
 * g_ambientSoundChannelState[0] state) - retail keeps this as a
 * separate, textually-duplicated copy rather than sharing one function,
 * and additionally kicks off MaybeUpdateMusicStreamState every frame
 * right after. This resolves MaybeUpdateAmbientSoundChannel's own open
 * question ("likely also driven per-frame through a callback table
 * elsewhere, not yet found") - this function is that per-frame driver,
 * just a separate compiled copy, not a call to it. `elapsed` (the
 * frame's VI-retrace tick count) is a genuine dead argument: MainLoop.c's
 * call site passes it (confirmed via disasm - the caller reloads
 * `elapsed` into r3 right before the call, on both of its own call
 * paths), but this function's body never reads it.
 */
void UpdateAmbientSoundChannelAndMusicStream(s32 elapsed) {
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

    MaybeUpdateMusicStreamState();
}
