#include <dolphin/types.h>
#include "game/AmbientSoundChannelState.h"
#include "game/StopAmbientTrack.h"
#include "game/SoundSystem.h"
#include "game/AmbientSoundChannel.h"

#pragma inline_depth(5)
/**
 * @note Address: 0x800CCEAC
 * @note Size: 0xC8
 * @note Match: 100% (fuzzy)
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
#pragma inline_depth reset

#pragma inline_depth(5)
/**
 * @note Address: 0x800CCDE4
 * @note Size: 0xC8
 * @note Match: 100.00% (fuzzy)
 *
 * Which ambient channel has `trackId` loaded, or -1 if none; callers load
 * the track when it isn't.
 */
s32 FindAmbientTrackChannel(s32 trackId) {
    return FindChannelForTrack(trackId);
}
#pragma inline_depth reset

#pragma inline_depth(5)
/**
 * @note Address: 0x800CC850
 * @note Size: 0x594
 * @note Match: 100.00% (fuzzy)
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
#pragma inline_depth reset

#pragma inline_depth(5)
/**
 * @note Address: 0x800CC804
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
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
#pragma inline_depth reset
