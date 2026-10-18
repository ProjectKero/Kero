#include <stddef.h>

#include "game/AssetTables.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
#include "game/StopAmbientTrack.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/SoundSystem.h"
#include "game/AmbientSoundChannel.h"
#include "musyx/musyx.h"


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
