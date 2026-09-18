#include <dolphin/types.h>
#include "game/AmbientSoundChannelState.h"
#include "game/StopAmbientTrack.h"
#include "game/fn_800CC850.h"

/**
 * @note Address: 0x800CC804
 * @note Size: 0x4C
 * @note Match: 85.21% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap (sits inside
 * the still-mostly-unclaimed 0x800CC770-0x800CCF74 run, alongside
 * LoadAndPlayAmbientTrackFromDvd/fn_800CC850/fn_800CCDE4/fn_800CCEAC). Stops the ambient
 * sound channel at `channelIndex`, if one is currently loaded: calls
 * fn_800CC850 (still raw asm) with the loaded track id, then resets
 * `loadedTrackId` back to -1 (the idle sentinel). Confirmed via disasm:
 * `g_ambientSoundChannelState` really does sit at 0x80269950 (matches
 * symbols.txt exactly), and the update-form `lwzu` load leaves `r3`
 * holding the pre-reset `loadedTrackId` value at the `fn_800CC850` call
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
void StopAmbientTrack(s32 channelIndex) {
    AmbientSoundChannelState *chanState = &g_ambientSoundChannelState[channelIndex];

    if (chanState->loadedTrackId != -1) {
        fn_800CC850(chanState->loadedTrackId);
        chanState->loadedTrackId = -1;
    }
}
