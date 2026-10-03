#include <dolphin/types.h>
#include "game/AmbientSoundChannel.h"
#include "game/AmbientSoundChannelState.h"
#include "game/AcquireSoundChannel.h"
#include "game/ReleaseSoundChannel.h"
#include "game/SetSoundChannelVolume.h"
#include "game/UpdateMusicStreamState.h"
#include "game/UpdateAmbientSoundChannelAndMusicStream.h"


/**
 * @note Address: 0x800CBC44
 * @note Size: 0xF4
 * @note Match: 100% (fuzzy)
 *
 * Called once per frame from MainLoop.c. Drives the SAME single
 * persistent ambient-channel crossfade state machine as the standalone
 * game/AmbientSoundChannel.c:UpdateAmbientSoundChannel (identical
 * acquire -> fade-out -> release -> re-acquire logic against the same
 * g_ambientSoundChannelState[0] state) - retail keeps this as a
 * separate, textually-duplicated copy rather than sharing one function,
 * and additionally kicks off UpdateMusicStreamState every frame
 * right after. This resolves UpdateAmbientSoundChannel's own open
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
            AcquireSoundChannel(state->requestedChannelPlus1 - 1);
            state->phase = 1;
        }
        break;
    case 1:
        if (state->activeChannelPlus1 != state->requestedChannelPlus1) {
            SetSoundChannelVolume(state->activeChannelPlus1 - 1, 0, 1000);
            g_ambientSoundFadeTimer = 0x1E;
            state->phase = 2;
        }
        break;
    case 2:
        if (g_ambientSoundFadeTimer != 0) {
            g_ambientSoundFadeTimer -= 1;
            break;
        }
        ReleaseSoundChannel(state->activeChannelPlus1 - 1);
        state->activeChannelPlus1 = 0;
        state->phase = 0;
        break;
    }

    UpdateMusicStreamState();
}
