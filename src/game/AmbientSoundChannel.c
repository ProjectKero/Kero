#include "game/AmbientSoundChannel.h"
#include "game/AmbientSoundChannelState.h"
#include "game/SoundSystem.h"
#include "game/UpdateAmbientSoundChannelAndMusicStream.h"
#include "musyx/musyx.h"
#include "game/FadeMusicStreamVolume.h"
#include <stddef.h>
#include "game/AssetTables.h"
#include "game/SongBank.h"
#include "game/LoadDvdAssetEntry.h"

/* Makes the requested channel the active one and takes it, phase 1. */
static inline void StartRequestedAmbientChannel(AmbientSoundChannelState *state) {
    state->activeChannelPlus1 = state->requestedChannelPlus1;
    AcquireSoundChannel(state->requestedChannelPlus1 - 1);
    state->phase = 1;
}

/* Fades the active channel out over a second, phase 2. */
static inline void FadeOutAmbientChannel(AmbientSoundChannelState *state) {
    SetSoundChannelVolume(state->activeChannelPlus1 - 1, 0, 1000);
    g_ambientSoundFadeTimer = 0x1E;
    state->phase = 2;
}

/**
 * @note Address: 0x800CBC44
 * @note Size: 0xF4
 * @note Match: 100%
 *
 * Called once per frame from MainLoop. Drives the SAME single persistent
 * ambient-channel crossfade state machine as the standalone
 * game/AmbientSoundChannel.c:UpdateAmbientSoundChannel (identical acquire ->
 * fade-out -> release -> re-acquire logic against the same
 * g_ambientSoundChannelState[0] state) - retail keeps this as a separate,
 * textually-duplicated copy rather than sharing one function, and
 * additionally kicks off UpdateMusicStreamState every frame right after. This
 * resolves UpdateAmbientSoundChannel's own open question ("likely also driven
 * per-frame through a callback table elsewhere, not yet found") - this
 * function is that per-frame driver, just a separate compiled copy, not a
 * call to it. `elapsed` (the frame's VI-retrace tick count) is a genuine dead
 * argument: MainLoop's call site passes it, but this function's body never
 * reads it.
 */
void UpdateAmbientSoundChannelAndMusicStream(s32 elapsed) {
    AmbientSoundChannelState *state = &g_ambientSoundChannelState[0];

    switch (state->phase) {
    case 0:
        if (state->requestedChannelPlus1 != 0) {
            StartRequestedAmbientChannel(state);
        }
        break;
    case 1:
        if (state->activeChannelPlus1 != state->requestedChannelPlus1) {
            FadeOutAmbientChannel(state);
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

/**
 * @note Address: 0x800CBC24
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Target of ForwardTwoValues35's OpSetMusicStreamVolumeRamp -
 * forwards both incoming argSlot values unchanged into
 * SetMusicStreamVolumeRamp (targetVolume, durationMs).
 */
void FadeMusicStreamVolume(s32 targetVolume, s32 durationMs) {
    SetMusicStreamVolumeRamp(targetVolume, durationMs);
}

AmbientSoundChannelState g_ambientSoundChannelState[8];

/* This unit's .sbss, defined last-first: MWCC emits uninitialized small data in
 * reverse order. */
void *g_songBankBuffer;
u8 g_ambientSoundFadeTimer;

/* 16 consecutive 8-byte metadata records read alongside songs.pack's own
 * offset table (1 per song) - real per-field meaning not confirmed, see
 * game/SongBank.h's own top comment. */

/**
 * @note Address: 0x800CBB88
 * @note Size: 0x9C
 * @note Match: 100%
 *
 * The music/song-bank loader. See game/SongBank.h for the full writeup. Sole
 * known caller: GameBoot's boot-sequence switch, case 6 (run once at
 * boot).
 */
void LoadSongBank(void) {
    s32 size;
    SongBankSourceEntry *table = g_songBankSources;
    s32 i;
    u8 *buf;

    InitSongBankTable(0x10);

    buf = (u8 *) LoadDvdAssetEntry(&g_songsPackPath, &size);
    if (buf != NULL) {
        u32 *offsets = (u32 *) buf;

        for (i = 0; i < 0x10; i++, table++) {
            SetSongBankEntry(i, table->groupId, table->songId, buf + offsets[i + 1]);
        }
    }

    g_songBankBuffer = buf;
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
void SetAmbientSoundChannel(s32 unused, s32 channelPlusOne) {
    g_ambientSoundChannelState[0].requestedChannelPlus1 = channelPlusOne;
}

/**
 * @note Address: 0x800CBB44
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Fades the ambient channel to `volume` over `fadeMs` (see
 * SetSoundChannelVolume). The first parameter is unused.
 */
void SetAmbientSoundChannelVolume(s32 unused, s32 volume, s32 fadeMs) {
    SetSoundChannelVolume(g_ambientSoundChannelState[0].activeChannelPlus1 - 1, volume, fadeMs);
}

/* g_ambientSoundChannelState is an 8-entry array (see
 * include/game/AmbientSoundChannelState.h). Every function in this file only
 * touches fixed offsets 0/1/2 of slot [0]: its `phase`/`activeChannelPlus1`/
 * `requestedChannelPlus1` fields are the "which physical channel is the
 * ambient bus currently driving" bookkeeping, independent of (but
 * co-resident with) slot [0]'s `loadedTrackId`, which the array-indexed
 * functions in game/AmbientSoundChannel_2.c use. */

/* Real global (.sbss, 1 byte) - countdown timer (ticks) for the fade-out
 * before ReleaseSoundChannel actually runs. */

/**
 * @note Address: 0x800CBA54
 * @note Size: 0xF0
 * @note Match: 100%
 *
 * One confirmed caller (InitVsSetupState) calls this directly.
 * game/UpdateAmbientSoundChannelAndMusicStream.c (MainLoop's own per-frame
 * driver) is a separate, textually-duplicated copy of this exact same
 * logic - not a caller of this function. Drives a single
 * persistent "ambient" sound channel through acquire -> (on a channel
 * change) fade-out -> release -> re-acquire, so switching requested
 * channels crossfades instead of cutting off abruptly.
 */
void UpdateAmbientSoundChannel(void) {
    AmbientSoundChannelState *state = &g_ambientSoundChannelState[0];

    switch (state->phase) {
    case 0:
        if (state->requestedChannelPlus1 != 0) {
            StartRequestedAmbientChannel(state);
        }
        break;
    case 1:
        if (state->activeChannelPlus1 != state->requestedChannelPlus1) {
            FadeOutAmbientChannel(state);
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
}
