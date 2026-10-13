#include <dolphin/types.h>
#include "game/AssetTables.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
#include "game/AmbientSoundChannelState.h"
#include "game/StopAmbientTrack.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/SoundSystem.h"
#include "game/AmbientSoundChannel.h"


/**
 * @note Address: 0x800CC770
 * @note Size: 0x94
 *
 * Starts sound bank `b` on ambient channel `a` by loading it from the DVD:
 * returns -1 if the channel already has it; otherwise stops the channel's
 * track, records the new one, loads the bank and pushes it as a sound
 * group (PushSoundGroup's index), or returns -1 if the load fails.
 * @note Match: 100%
 */
s32 LoadAndPlayAmbientTrackFromDvd(s32 a, s32 b) {
    SfxBankEntry *track = &g_sfxBanks[b];
    s32 loadedSize;
    void *handle;

    if (track->id == g_ambientSoundChannelState[a].loadedTrackId) {
        return -1;
    }

    StopAmbientTrack(a);
    g_ambientSoundChannelState[a].loadedTrackId = track->id;

    handle = LoadDvdAssetEntry(&track->path, &loadedSize);
    if (handle != NULL) {
        return PushSoundGroup(track->id, handle);
    }
    return -1;
}
