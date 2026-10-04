#include <dolphin/types.h>
#include "game/AmbientSoundChannel.h"
#include "game/AmbientSoundChannelState.h"
#include "game/AcquireSoundChannel.h"
#include "game/ReleaseSoundChannel.h"
#include "game/SetSoundChannelVolume.h"
#include "game/DvdAssetPaths.h"
#include "game/SongBank.h"
#include "game/LoadDvdAssetEntry.h"

/* This unit's .sbss, defined last-first: MWCC emits uninitialized small data in
 * reverse order. */
void *g_songBankBuffer;
u8 g_ambientSoundFadeTimer;

/* RESOLVED 2026-09-04: g_ambientSoundChannelState is a real 8-entry array
 * (see include/game/AmbientSoundChannelState.h for the full derivation via
 * disasm of PlayAmbientTrack/StopAmbientTrack's real index math). Every
 * function in THIS file only ever touches fixed offsets 0/1/2 of slot [0]
 * (never indexed by a variable) - that's real, confirmed behavior, not an
 * unresolved ambiguity: slot [0]'s `phase`/`activeChannelPlus1`/
 * `requestedChannelPlus1` fields are dedicated "which physical channel is
 * the ambient bus currently driving" bookkeeping, independent of (but
 * co-resident with) slot [0]'s own `loadedTrackId` field the array-indexed
 * functions in game/AmbientSoundChannel_2.c use. */

/* Real global (.sbss, 1 byte) - countdown timer (ticks) for the fade-out
 * before ReleaseSoundChannel actually runs. */

/**
 * @note Address: 0x800CBA54
 * @note Size: 0xF0
 * @note Match: 100% (fuzzy)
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
}

/**
 * @note Address: 0x800CBB44
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Fades the ambient channel to `volume` over `fadeMs` (see
 * SetSoundChannelVolume). The first parameter is unused.
 */
void SetAmbientSoundChannelVolume(s32 unused, s32 volume, s32 fadeMs) {
    SetSoundChannelVolume(g_ambientSoundChannelState[0].activeChannelPlus1 - 1, volume, fadeMs);
}

/**
 * @note Address: 0x800CBB78
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Setter: called with 0 by nearly every game state's exit handler to stop
 * this state's ambient channel request; the first parameter is dead in the
 * real function (loaded into r3 but never read) - kept only so callers
 * built against the old placeholder signature still link.
 */
void SetAmbientSoundChannel(s32 unused, s32 channelPlusOne) {
    g_ambientSoundChannelState[0].requestedChannelPlus1 = (s8) channelPlusOne;
}

/* 16 consecutive 8-byte metadata records read alongside songs.pack's own
 * offset table (1 per song) - real per-field meaning not confirmed, see
 * game/SongBank.h's own top comment. */
extern SongBankSourceEntry g_songBankSources[0x10];

/**
 * @note Address: 0x800CBB88
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * The music/song-bank loader. See game/SongBank.h for the full writeup. Sole
 * known caller: game/GameBoot.c's boot-sequence switch, case 6 (run once at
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
