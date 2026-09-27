#include <dolphin/types.h>
#include "game/AmbientSoundChannelState.h"
#include "game/StopAmbientTrack.h"
#include "game/SoundGroupStack.h"

/**
 * @note Address: 0x800CC804
 * @note Size: 0x4C
 * @note Match: 85.21% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap (sits inside
 * the still-mostly-unclaimed 0x800CC770-0x800CCF74 run, alongside
 * LoadAndPlayAmbientTrackFromDvd/ReleaseAmbientTrack/FindAmbientTrackChannel/FindChannelForTrack). Stops the ambient
 * sound channel at `channelIndex`, if one is currently loaded: calls
 * ReleaseAmbientTrack (still raw asm) with the loaded track id, then resets
 * `loadedTrackId` back to -1 (the idle sentinel). Confirmed via disasm:
 * `g_ambientSoundChannelState` really does sit at 0x80269950 (matches
 * symbols.txt exactly), and the update-form `lwzu` load leaves `r3`
 * holding the pre-reset `loadedTrackId` value at the `ReleaseAmbientTrack` call
 * site untouched - so its argument is genuinely that value, not the
 * channel index or `chanState` pointer.
 *
 * NOT byte-identical (6 real diffs, raw_bytes_match) - configure.py
 * previously falsely claimed Matching, corrected via the periodic audit.
 * Retail's real shape uses the `lwzu`/final-`stw`-at-offset-0 idiom (a
 * single pointer computed once, the update-form load advances it, and
 * the trailing reset store then uses offset 0 off the ALREADY-ADVANCED
 * register) - tried the standard "declare one pointer with the offset
 * folded in" lever (both with and without caching the loaded value in
 * a separate local) and both regressed further (6 -> 17 diffs, real
 * length growth) rather than triggering the update form here - not
 * chased further this pass, a real but unresolved gap.
 */
/* Which of the 8 ambient channels has `trackId` loaded, or -1. */
static inline s32 FindChannelForTrack(s32 trackId) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (trackId == g_ambientSoundChannelState[i].loadedTrackId) {
            return i;
        }
    }
    return -1;
}

void StopAmbientTrack(s32 channelIndex) {
    AmbientSoundChannelState *chanState = &g_ambientSoundChannelState[channelIndex];

    if (chanState->loadedTrackId != -1) {
        ReleaseAmbientTrack(chanState->loadedTrackId);
        chanState->loadedTrackId = -1;
    }
}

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
