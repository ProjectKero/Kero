#include <dolphin/types.h>
#include "musyx/musyx.h"
#include "game/AcquireSoundChannel.h"
#include "game/ReleaseSoundChannel.h"
#include "game/SetSoundChannelVolume.h"
#include "game/SongBank.h"
#include "game/SoundBankState.h"

/* A song "channel" is an index into g_songBankState.songTable; these start,
 * stop and fade that song's MusyX sequence. */

/**
 * @note Address: 0x800CD71C
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Lazily allocates a sound object for SongBankEntry[channel] if it isn't
 * already playing, then returns the entry's
 * current handle either way - the freshly acquired one, or the
 * already-allocated one if this call was a no-op.
 */
s32 AcquireSoundChannel(s32 channel) {
    SongBankEntry *entry = &g_songBankState.songTable[channel];
    u32 handle = entry->handle;

    if (handle == SND_SEQ_ERROR_ID) {
        entry->playPara.flags = SND_PLAYPARA_VOLUME;
        entry->playPara.volume.time = 0;
        entry->playPara.volume.target = 0x7F;
        handle = sndSeqPlayEx(entry->groupId, entry->songId, entry->arrangement, &entry->playPara, 0);
        entry->handle = handle;
    }
    return handle;
}

/**
 * @note Address: 0x800CD798
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Releases SongBankEntry[channel]'s sound object (if currently allocated)
 * and resets its handle back to the "not allocated" sentinel.
 */
void ReleaseSoundChannel(s32 channel) {
    SongBankEntry *entry = &g_songBankState.songTable[channel];

    if (entry->handle != SND_SEQ_ERROR_ID) {
        sndSeqStop(entry->handle);
        entry->handle = SND_SEQ_ERROR_ID;
    }
}

/**
 * @note Address: 0x800CD7EC
 * @note Size: 0x74
 * @note Match: 99.31% (fuzzy)
 *
 * Fades song `channel` to `volume` (0-256) over `fadeMs` milliseconds, if
 * it is playing; fading to 0 pauses it. Retail falls off the end without
 * a return value.
 *
 * NonMatching: retail forms the entry pointer in r3, this build in r4.
 */
s32 SetSoundChannelVolume(s32 channel, s32 volume, s32 fadeMs) {
    SongBankEntry *entry = &g_songBankState.songTable[channel];

    if (entry->handle != SND_SEQ_ERROR_ID) {
        sndSeqVolume((volume * 0x7F) >> 8, fadeMs, entry->handle,
                     (volume != 0) ? SND_SEQVOL_CONTINUE : SND_SEQVOL_PAUSE);
    }
}
