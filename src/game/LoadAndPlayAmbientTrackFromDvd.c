#include <dolphin/types.h>
#include "game/LoadAndPlayAmbientTrackFromDvd.h"
#include "game/AmbientSoundChannelState.h"
#include "game/StopAmbientTrack.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/fn_800CD660.h"

extern u8 lbl_801677F8[0xC0]; /* same real ambient-track descriptor table game/AmbientSoundChannel_2.c's own MaybePlayAmbientTrack indexes */

/**
 * @note Address: 0x800CC770
 * @note Size: 0x94
 * @note Match: 89.7% (fuzzy)
 *
 * Sibling of game/AmbientSoundChannel_2.c's own MaybePlayAmbientTrack -
 * same dedup-check/cleanup shape against the same
 * `g_ambientSoundChannelState[a]`/`lbl_801677F8[b]` pair, but loading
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
    s32 *track = (s32 *) (lbl_801677F8 + b * 8);
    AmbientSoundChannelState *chanState = &g_ambientSoundChannelState[a];
    s32 loadedSize;
    void *handle;

    if (track[0] == chanState->loadedTrackId) {
        return -1;
    }

    StopAmbientTrack(a);
    chanState->loadedTrackId = track[0];

    handle = LoadDvdAssetEntry(track + 1, &loadedSize);
    if (handle != NULL) {
        return fn_800CD660(track[0], (u32) handle);
    }
    return -1;
}
