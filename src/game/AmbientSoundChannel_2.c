#include <dolphin/types.h>
#include "game/AssetTables.h"
#include "doom/z_zone.h"
#include "game/AmbientSoundChannelState.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/SoundSystem.h"
#include "game/OpenAndReadDvdAudioStream.h"
#include "game/StopAmbientTrack.h"
#include "game/AmbientSoundChannel_2.h"
#include "game/AmbientSoundChannel.h"

/* g_ambientSoundChannelState is a real 8-entry array (see
 * include/game/AmbientSoundChannelState.h) - game/AmbientSoundChannel.c's
 * own functions only ever touch slot [0]'s fixed bytes 0-2, consistent
 * with (not conflicting with) this file's per-channel `loadedTrackId`
 * at slot [N]'s offset 4. */

/**
 * @note Address: 0x800CC690
 * @note Size: 0xE0
 * @note Match: 100% (fuzzy)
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
