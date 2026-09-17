#include <dolphin/types.h>
#include "game/GameHeap.h"
#include "game/AmbientSoundChannelState.h"
#include "game/fn_800A112C.h"
#include "game/fn_800CD660.h"
#include "game/OpenAndReadDvdAudioStream.h"

/* RESOLVED 2026-09-04: g_ambientSoundChannelState is a real 8-entry array
 * (see include/game/AmbientSoundChannelState.h for the full derivation).
 * THIS function's own real index math (`slwi r7,channel,3` in retail disasm
 * at 0x800CC690) is the direct evidence that it's an array, not the single
 * 3-flag-byte struct game/AmbientSoundChannel.c's own functions alone would
 * suggest - that file only ever touches slot [0]'s own fixed bytes 0-2 (see
 * its comment), fully consistent with (not conflicting with) this file's
 * per-channel `loadedTrackId` field at slot [N]'s offset 4. Reconciled into
 * the one shared AmbientSoundChannelState type. */

/* Real ambient-track descriptor table (.data:0x801677F8, 0xC0 bytes = 24
 * entries of 8 bytes each) - real field layout beyond the offset-4 track
 * ID this function reads is unconfirmed. */
extern u8 lbl_801677F8[0xC0];

/* StopAmbientTrack's real, confirmed-via-disasm signature is
 * (s32 channelIndex) - see game/StopAmbientTrack.h (game/LevelStateExit.c has
 * the correctly-typed caller). This call site's own `channel` parameter
 * is already sitting in r3, untouched since function entry, at the
 * point of the call - the real arg arrives "for free" via register
 * reuse, verified raw_bytes_match-identical around this call (the
 * function's own remaining diffs are all elsewhere, a lwzu-addressing
 * residual). Real body not yet ported. */
extern void StopAmbientTrack(void); /* real body not yet ported */
 /* now landed - see game/OpenAndReadDvdAudioStream.c. Confirmed a DVD stream open+full read into a fresh heap buffer; `desc`'s own first field (here `track+1`, i.e. the descriptor's own byte offset 4) is a filename-format-string pointer */
 /* real body not yet ported - likely registers loaded audio data with the sound engine */
 /* real body not yet ported - likely starts playback */

/**
 * @note Address: 0x800CC690
 * @note Size: 0xE0
 * @note Match: 79%
 *
 * Loads and starts an ambient/music track (from lbl_801677F8[trackIndex])
 * on the given ambient sound channel slot, unless that slot is already
 * playing the same track. Called twice from game/GameBoot.c right after
 * the language-select confirm (channel 0 <- track 0x14, channel 1 <- track
 * 0) - the boot splash's silence transitioning into the real title-screen
 * ambience.
 *
 * NonMatching, 12/57 raw diffs (down from an m2c-derived, never-verified
 * 13/57 - the dedup-check field was a real bug, not a tie-break: m2c had
 * read `track[1]` for both the "already playing this track" compare and
 * the cache-store, but ground-truth disasm shows retail reads/writes
 * `track[0]` (the same trackId field `fn_800CD660(track[0], ...)` already
 * uses at the end) - `track[1]` (byte offset 4) is a SEPARATE field, the
 * filename-format-string pointer `OpenAndReadDvdAudioStream` receives as `track + 1`.
 * Fixing this closed the field-offset mismatch entirely (every remaining
 * diff is now a plain register-tie-break/relocation-display artifact).
 * Remaining residual: retail folds the cached-trackId read into an
 * update-form `lwzu r0,0x4(r31)` and reuses the auto-incremented base for
 * the later same-address store; this compile keeps the plain `lwz`/`stw`
 * pair instead (an addressing-mode choice not directly expressible from
 * C source) - tried caching `&chanState[1]` into its own local and
 * swapping chanState/track declaration order, both regressed. RE-TRIED
 * 2026-09-04: rewriting chanState as `s32 *` + `chanState[1]`
 * array-subscript form (the fix for the unrelated lwzx/stwx indexed-
 * addressing plateau, see kero_indexed_load_store_plateau memory) and
 * swapping the dedup comparison's operand order - both zero effect,
 * byte-identical output either way; this is a genuinely different
 * addressing-mode class (update-form lwzu selection, not indexed
 * lwzx/stwx), that fix doesn't apply here. Not chased further. Several
 * sub-calls (OpenAndReadDvdAudioStream/fn_800A112C/fn_800CD660/StopAmbientTrack) aren't
 * landed themselves yet.
 */
s32 MaybePlayAmbientTrack(s32 channel, s32 trackIndex) {
    AmbientSoundChannelState *chanState = &g_ambientSoundChannelState[channel];
    s32 *track = (s32 *) (lbl_801677F8 + trackIndex * 8);
    void *scratch;
    u32 handle;
    s32 loadedSize;

    if (track[0] == chanState->loadedTrackId) {
        return -1;
    }

    StopAmbientTrack();
    chanState->loadedTrackId = track[0];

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
    handle = (u32) OpenAndReadDvdAudioStream(track + 1, &loadedSize);
    GameHeapFree(scratch);

    if (handle != 0) {
        u32 oldHandle = handle;
        handle = fn_800A112C(handle, loadedSize, &loadedSize);
        GameHeapFree((void *) oldHandle);
    }

    if (handle != 0) {
        return fn_800CD660(track[0], handle);
    }

    return -1;
}
