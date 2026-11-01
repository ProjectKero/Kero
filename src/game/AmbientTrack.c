#include <stddef.h>
#include "game/AssetTables.h"
#include "doom/z_zone.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/SoundSystem.h"
#include "game/OpenAndReadDvdAudioStream.h"
#include "game/StopAmbientTrack.h"
#include "game/AmbientSoundChannel_2.h"
#include "game/AmbientSoundChannel.h"
#include "musyx/musyx.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
#pragma inline_depth(5)
#pragma inline_depth reset

/**
 * @note Address: 0x800CCEAC
 * @note Size: 0xC8
 * @note Match: 100%
 *
 * Which of the 8 ambient channels has `trackId` loaded, or -1.
 */
s32 FindChannelForTrack(s32 trackId) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (trackId == g_ambientSoundChannelState[i].loadedTrackId) {
            return i;
        }
    }
    return -1;
}

/**
 * @note Address: 0x800CCDE4
 * @note Size: 0xC8
 * @note Match: 100%
 *
 * Which ambient channel has `trackId` loaded, or -1 if none; callers load
 * the track when it isn't.
 */
s32 FindAmbientTrackChannel(s32 trackId) {
    return FindChannelForTrack(trackId);
}

/**
 * @note Address: 0x800CC850
 * @note Size: 0x594
 * @note Match: 100%
 *
 * Unloads ambient track `trackId`: first any track whose sound group was
 * pushed on top of it (recursively), then its own group, then frees its
 * channel.
 */
void ReleaseAmbientTrack(s32 trackId) {
    if (trackId != -1) {
        s32 channel = FindChannelForTrack(trackId);

        if (channel != -1) {
            s32 top = GetTopSoundGroup();

            if (top != -1 && top != trackId) {
                ReleaseAmbientTrack(top);
            }
            PopSoundGroup(trackId);
            g_ambientSoundChannelState[channel].loadedTrackId = -1;
        }
    }
}

/**
 * @note Address: 0x800CC804
 * @note Size: 0x4C
 * @note Match: 100%
 *
 * Unloads whatever ambient track channel `channelIndex` has loaded.
 */
void StopAmbientTrack(s32 channelIndex) {
    s32 trackId = g_ambientSoundChannelState[channelIndex].loadedTrackId;

    if (trackId != -1) {
        ReleaseAmbientTrack(trackId);
        g_ambientSoundChannelState[channelIndex].loadedTrackId = -1;
    }
}

/**
 * @note Address: 0x800CC770
 * @note Size: 0x94
 * @note Match: 100%
 *
 * Starts sound bank `trackIndex` on ambient channel `channel` by loading it from the DVD:
 * returns -1 if the channel already has it; otherwise stops the channel's
 * track, records the new one, loads the bank and pushes it as a sound
 * group (PushSoundGroup's index), or returns -1 if the load fails.
 */
s32 LoadAndPlayAmbientTrackFromDvd(s32 channel, s32 trackIndex) {
    SfxBankEntry *track = &g_sfxBanks[trackIndex];
    s32 loadedSize;
    void *handle;

    if (track->id == g_ambientSoundChannelState[channel].loadedTrackId) {
        return -1;
    }

    StopAmbientTrack(channel);
    g_ambientSoundChannelState[channel].loadedTrackId = track->id;

    handle = LoadDvdAssetEntry(&track->path, &loadedSize);
    if (handle != NULL) {
        return PushSoundGroup(track->id, handle);
    }
    return -1;
}

/* g_ambientSoundChannelState is an 8-entry array (see
 * include/game/AmbientSoundChannelState.h): game/AmbientSoundChannel.c's
 * functions only touch slot [0]'s bytes 0-2, while this file uses each
 * channel's `loadedTrackId`. */

/**
 * @note Address: 0x800CC690
 * @note Size: 0xE0
 * @note Match: 100%
 *
 * Loads sound bank g_sfxBanks[trackIndex] onto ambient channel `channel`
 * and pushes it as a MusyX sound group, unless the channel already has
 * it. Returns the group's stack index, or -1. GameBoot calls it right
 * after the language-select confirm (channel 0 <- track 0x14, channel 1
 * <- track 0) to start the title-screen ambience.
 */
s32 PlayAmbientTrack(s32 channel, s32 trackIndex) {
    SfxBankEntry *track = &g_sfxBanks[trackIndex];
    void *scratch;
    u8 *data;
    s32 loadedSize;

    if (track->id == g_ambientSoundChannelState[channel].loadedTrackId) {
        return -1;
    }

    StopAmbientTrack(channel);
    g_ambientSoundChannelState[channel].loadedTrackId = track->id;

    /* Holds 4MB of heap free for the duration of the read. */
    scratch = Z_Malloc(0x400000);
    data = OpenAndReadDvdAudioStream(&track->path, &loadedSize);
    Z_Free(scratch);

    if (data != NULL) {
        u8 *compressed = data;

        data = DecompressLzBuffer(compressed, loadedSize, &loadedSize);
        Z_Free(compressed);
    }

    if (data != NULL) {
        return PushSoundGroup(track->id, data);
    }

    return -1;
}
