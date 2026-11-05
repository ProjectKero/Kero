#include "game/AmbientSoundChannel.h"
#include "game/AmbientSoundChannelState.h"
#include "game/SoundSystem.h"
#include "musyx/musyx.h"
#include <stddef.h>
#include "game/AssetTables.h"
#include "game/LoadLevelThread.h"

/* Makes the requested channel the active one and takes it
 * (AMBIENT_CHANNEL_PHASE_ACTIVE). */
static inline void StartRequestedAmbientChannel(AmbientSoundChannelState *state) {
    state->activeChannelPlus1 = state->requestedChannelPlus1;
    AcquireSoundChannel(state->requestedChannelPlus1 - 1);
    state->phase = AMBIENT_CHANNEL_PHASE_ACTIVE;
}

/* Fades the active channel out over a second
 * (AMBIENT_CHANNEL_PHASE_FADE_OUT). */
static inline void FadeOutAmbientChannel(AmbientSoundChannelState *state) {
    SetSoundChannelVolume(state->activeChannelPlus1 - 1, 0, 1000);
    g_ambientSoundFadeTimer = 0x1E;
    state->phase = AMBIENT_CHANNEL_PHASE_FADE_OUT;
}

/**
 * @note Address: 0x800CBC44
 * @note Size: 0xF4
 * @note Match: 100%
 *
 * Called once per frame from MainLoop. Runs the same ambient-channel
 * crossfade state machine as UpdateAmbientSoundChannel (acquire -> fade-out
 * -> release -> re-acquire on g_ambientSoundChannelState[0]) as its own
 * copy, then updates the music stream (UpdateMusicStreamState). `elapsed`
 * (the frame's VI-retrace tick count) is unused.
 */
void UpdateAmbientSoundChannelAndMusicStream(s32 elapsed) {
    AmbientSoundChannelState *state = &g_ambientSoundChannelState[0];

    switch (state->phase) {
    case AMBIENT_CHANNEL_PHASE_IDLE:
        if (state->requestedChannelPlus1 != 0) {
            StartRequestedAmbientChannel(state);
        }
        break;
    case AMBIENT_CHANNEL_PHASE_ACTIVE:
        if (state->activeChannelPlus1 != state->requestedChannelPlus1) {
            FadeOutAmbientChannel(state);
        }
        break;
    case AMBIENT_CHANNEL_PHASE_FADE_OUT:
        if (g_ambientSoundFadeTimer != 0) {
            g_ambientSoundFadeTimer -= 1;
            break;
        }
        ReleaseSoundChannel(state->activeChannelPlus1 - 1);
        state->activeChannelPlus1 = 0;
        state->phase = AMBIENT_CHANNEL_PHASE_IDLE;
        break;
    }

    UpdateMusicStreamState();
}

/**
 * @note Address: 0x800CBC24
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Called by the script native OpSetMusicStreamVolumeRamp; forwards both
 * values unchanged to SetMusicStreamVolumeRamp.
 */
void FadeMusicStreamVolume(s32 targetVolume, s32 durationMs) {
    SetMusicStreamVolumeRamp(targetVolume, durationMs);
}

/* An 8-entry array (see include/game/AmbientSoundChannelState.h). This
 * file only uses slot [0]'s `phase`/`activeChannelPlus1`/
 * `requestedChannelPlus1`: which physical channel the ambient bus is
 * driving. Slot [0]'s `loadedTrackId` belongs to the array-indexed
 * functions in game/AmbientSoundChannel_2.c. */
AmbientSoundChannelState g_ambientSoundChannelState[8];

void *g_songBankBuffer;
/* Countdown (ticks) of the fade-out before ReleaseSoundChannel runs. */
u8 g_ambientSoundFadeTimer;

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

    buf = LoadDvdAssetEntry(&g_songsPackPath, &size);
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
 * this state's ambient channel request. The first parameter is unused.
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

/**
 * @note Address: 0x800CBA54
 * @note Size: 0xF0
 * @note Match: 100%
 *
 * Called by InitVsSetupState. UpdateAmbientSoundChannelAndMusicStream
 * (MainLoop's per-frame driver) has its own copy of this logic. Drives a single
 * persistent "ambient" sound channel through acquire -> (on a channel
 * change) fade-out -> release -> re-acquire, so switching requested
 * channels crossfades instead of cutting off abruptly.
 */
void UpdateAmbientSoundChannel(void) {
    AmbientSoundChannelState *state = &g_ambientSoundChannelState[0];

    switch (state->phase) {
    case AMBIENT_CHANNEL_PHASE_IDLE:
        if (state->requestedChannelPlus1 != 0) {
            StartRequestedAmbientChannel(state);
        }
        break;
    case AMBIENT_CHANNEL_PHASE_ACTIVE:
        if (state->activeChannelPlus1 != state->requestedChannelPlus1) {
            FadeOutAmbientChannel(state);
        }
        break;
    case AMBIENT_CHANNEL_PHASE_FADE_OUT:
        if (g_ambientSoundFadeTimer != 0) {
            g_ambientSoundFadeTimer -= 1;
            break;
        }
        ReleaseSoundChannel(state->activeChannelPlus1 - 1);
        state->activeChannelPlus1 = 0;
        state->phase = AMBIENT_CHANNEL_PHASE_IDLE;
        break;
    }
}
