#include <dolphin/types.h>
#include "game/SfxBank.h"
#include "game/GameHeap.h"
#include "game/AmbientSoundChannelState.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/SoundGroupStack.h"
#include "game/OpenAndReadDvdAudioStream.h"
#include "game/StopAmbientTrack.h"

/* g_ambientSoundChannelState is a real 8-entry array (see
 * include/game/AmbientSoundChannelState.h) - game/AmbientSoundChannel.c's
 * own functions only ever touch slot [0]'s fixed bytes 0-2, consistent
 * with (not conflicting with) this file's per-channel `loadedTrackId`
 * at slot [N]'s offset 4. */

/* StopAmbientTrack's real body is not yet ported. */

/**
 * @note Address: 0x800CC690
 * @note Size: 0xE0
 * @note Match: 79%
 *
 * Loads sound bank g_sfxBanks[trackIndex]
 * on the given ambient sound channel slot, unless that slot is already
 * playing the same track. Called twice from game/GameBoot.c right after
 * the language-select confirm (channel 0 <- track 0x14, channel 1 <- track
 * 0) - the boot splash's silence transitioning into the real title-screen
 * ambience.
 *
 * NonMatching, 11/57 raw diffs. Retail folds the cached-trackId read
 * into an update-form `lwzu r0,0x4(r31)` and reuses the auto-incremented
 * base for the later same-address store; this compile keeps a plain
 * `lwz`/`stw` pair instead (an addressing-mode choice not directly
 * expressible from C source). Tried: caching `&chanState[1]` into its
 * own local; swapping chanState/track declaration order; rewriting
 * chanState as `s32 *` + `chanState[1]` array-subscript form; swapping
 * the dedup comparison's operand order - all zero effect or regressed.
 * Several sub-calls (OpenAndReadDvdAudioStream/DecompressLzBuffer/PushSoundGroup/
 * StopAmbientTrack) aren't landed themselves yet.
 */
s32 PlayAmbientTrack(s32 channel, s32 trackIndex) {
    AmbientSoundChannelState *chanState = &g_ambientSoundChannelState[channel];
    SfxBankEntry *track = &g_sfxBanks[trackIndex];
    void *scratch;
    u8 *data;
    s32 loadedSize;

    if (track->id == chanState->loadedTrackId) {
        return -1;
    }

    StopAmbientTrack(channel);
    chanState->loadedTrackId = track->id;

    /* scratch is never passed into OpenAndReadDvdAudioStream or read again, but the free
     * happens AFTER the call, not before it - so this isn't a preflight
     * capacity check (that would free before calling). The 4MB stays
     * reserved for the whole load, which means OpenAndReadDvdAudioStream is consuming
     * that headroom some other way than through this pointer - most likely
     * it queries the heap's own current free space/high-water mark
     * internally and streams into memory this reservation guarantees is
     * available, rather than receiving an explicit buffer arg. Not
     * confirmed - OpenAndReadDvdAudioStream's body isn't ported yet. */
    scratch = GameHeapAlloc(0x400000);
    data = OpenAndReadDvdAudioStream(&track->path, &loadedSize);
    GameHeapFree(scratch);

    if (data != NULL) {
        u8 *compressed = data;

        data = DecompressLzBuffer(compressed, loadedSize, &loadedSize);
        GameHeapFree(compressed);
    }

    if (data != NULL) {
        return PushSoundGroup(track->id, data);
    }

    return -1;
}
