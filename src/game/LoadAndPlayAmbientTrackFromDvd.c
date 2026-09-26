#include <dolphin/types.h>
#include "game/SfxBank.h"
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
#include "game/AmbientSoundChannelState.h"
#include "game/StopAmbientTrack.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/fn_800CD660.h"


/**
 * @note Address: 0x800CC770
 * @note Size: 0x94
 * @note Match: 89.7% (fuzzy)
 *
 * Sibling of game/AmbientSoundChannel_2.c's own MaybePlayAmbientTrack -
 * same dedup-check/cleanup shape against the same
 * `g_ambientSoundChannelState[a]`/`g_sfxBanks[b]` pair, but loading
 * the track directly via LoadDvdAssetEntry. No-op (returns -1) if
 * channel `a` is already playing track `b`; otherwise releases the
 * channel via StopAmbientTrack(a), records the new track ID, loads it, and
 * (on success) starts it via fn_800CD660(trackId, handle).
 *
 * Residual: a register-preference tie (retail assigns `track`/
 * `chanState` to r30/r31, this compile the other way around) plus the
 * same `lwzu`-addressing-mode gap MaybePlayAmbientTrack's own comment
 * documents as not independently expressible from C source.
 */
s32 LoadAndPlayAmbientTrackFromDvd(s32 a, s32 b) {
    SfxBankEntry *track = &g_sfxBanks[b];
    AmbientSoundChannelState *chanState = &g_ambientSoundChannelState[a];
    s32 loadedSize;
    void *handle;

    if (track->id == chanState->loadedTrackId) {
        return -1;
    }

    StopAmbientTrack(a);
    chanState->loadedTrackId = track->id;

    handle = LoadDvdAssetEntry(&track->path, &loadedSize);
    if (handle != NULL) {
        return fn_800CD660(track->id, (u32) handle);
    }
    return -1;
}
