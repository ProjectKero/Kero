#include <dolphin/types.h>
#include "game/GameHeap.h"

/* Real per-channel ambient-sound-channel state, real global already landed
 * (see game/AmbientSoundChannel.c). THIS function reveals it's actually an
 * array of 8 (0x40 / 8) 8-byte entries, not the single 3-flag-byte struct
 * AmbientSoundChannel.c's own comment assumes - that file only ever
 * touches entry 0's own bytes 0-2, so both readings are consistent (it
 * just never generalizes across channels the way this function does). Not
 * reconciled into one shared type yet - flagged for a future cleanup pass. */
extern u8 g_ambientSoundChannelState[0x40];

/* Real ambient-track descriptor table (.data:0x801677F8, 0xC0 bytes = 24
 * entries of 8 bytes each) - real field layout beyond the offset-4 track
 * ID this function reads is unconfirmed. */
extern u8 lbl_801677F8[0xC0];

extern void fn_800CC804(void); /* real body not yet ported */
extern u32 fn_8012E70C(void *desc, s32 *out); /* now landed - see game/fn_8012E70C.c. Confirmed a DVD stream open+full read into a fresh heap buffer; `desc`'s own first field (here `track+1`, i.e. the descriptor's own byte offset 4) is a filename-format-string pointer */
extern u32 fn_800A112C(u32 handle, s32 size, s32 *out); /* real body not yet ported - likely registers loaded audio data with the sound engine */
extern s32 fn_800CD660(s32 trackId, u32 handle); /* real body not yet ported - likely starts playback */

/**
 * @note Address: 0x800CC690
 * @note Size: 0xE0
 *
 * Loads and starts an ambient/music track (from lbl_801677F8[trackIndex])
 * on the given ambient sound channel slot, unless that slot is already
 * playing the same track. Called twice from game/GameBoot.c right after
 * the language-select confirm (channel 0 <- track 0x14, channel 1 <- track
 * 0) - the boot splash's silence transitioning into the real title-screen
 * ambience. Real logic derived via m2c, not yet independently byte-
 * diffed against retail; several sub-calls (fn_8012E70C/fn_800A112C/
 * fn_800CD660/fn_800CC804) aren't landed themselves yet.
 */
s32 MaybePlayAmbientTrack(s32 channel, s32 trackIndex) {
    u8 *chanState = g_ambientSoundChannelState + channel * 8;
    s32 *track = (s32 *) (lbl_801677F8 + trackIndex * 8);
    void *scratch;
    u32 handle;
    s32 loadedSize;

    if (track[1] == *(s32 *) (chanState + 4)) {
        return -1;
    }

    fn_800CC804();
    *(s32 *) (chanState + 4) = track[1];

    /* scratch is never passed into fn_8012E70C or read again, but the free
     * happens AFTER the call, not before it - so this isn't a preflight
     * capacity check (that would free before calling). The 4MB stays
     * reserved for the whole load, which means fn_8012E70C is consuming
     * that headroom some other way than through this pointer - most likely
     * it queries the heap's own current free space/high-water mark
     * internally and streams into memory this reservation guarantees is
     * available, rather than receiving an explicit buffer arg. Not
     * confirmed - fn_8012E70C's body isn't ported yet. */
    scratch = GameHeapAlloc(0x400000);
    handle = fn_8012E70C(track + 1, &loadedSize);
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
