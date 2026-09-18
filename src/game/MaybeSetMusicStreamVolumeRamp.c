#include <dolphin/types.h>
#include "game/MusicStreamState.h"

/**
 * @note Address: 0x800CD9C0
 * @note Size: 0x68
 * @note Match: 93.08% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap, address-
 * contiguous with the already-landed game/RequestMusicStreamStart.c
 * (0x800CDA2C) - sets a new music-stream volume-ramp target. Converts
 * `durationMs` to a frame count at 30 fps (`durationMs * 30 / 1000`);
 * if that's 0, jumps the ramp's own +0xE "current" field straight to
 * `targetVolume` (scaled to the same Q8 0-0x7F00 fixed-point range
 * RequestMusicStreamStart.c uses) with a 0 +0x12 "step", otherwise
 * leaves +0xE alone and instead computes +0x12 as the per-frame step
 * magnitude needed to reach the target over that many frames
 * (`ceil(abs(targetVolume - current) / frames)`). Either way, +0x10
 * "target" is set to `targetVolume` unconditionally. Real caller
 * confirmed: game/ForwardTwoValues35Target.c's ForwardToMaybeSetMusicStreamVolumeRamp (the
 * target of OpForwardTwoValues35, an actor-event opcode) forwards its
 * own 2 argSlot values here unchanged - an earlier pass had
 * mischaracterized both as dead/ignored (see that file's own doc
 * comment for the correction). Real struct/field names beyond what's
 * cited above are unconfirmed.
 *
 * NonMatching: real logic/control-flow/offsets confirmed via disasm
 * cross-check (instruction-for-instruction shape matches after fixing
 * 2 real bugs: the division needed to be unsigned - retail uses
 * mulhwu/divwu, not the signed mulhw/divw a plain `s32`/1000 division
 * produces - and `targetVolume << 8` needed to be re-derived
 * independently at each of its 3 use sites rather than cached into one
 * shared local, matching this project's well-documented "don't cache,
 * re-derive fresh" pattern). Remaining 15/26 real word diffs are a
 * pure register-allocation tie (which register holds the cached
 * `g_musicStreamState` base pointer, and which holds `frames - 1`) -
 * tried reordering the `framesMinus1` local's own declaration to match
 * retail's exact instruction position, closed one real ordering gap
 * but the register CHOICE itself didn't follow. Not chased further.
 */
void MaybeSetMusicStreamVolumeRamp(s32 targetVolume, s32 durationMs) {
    MusicStreamState *base = &g_musicStreamState;
    u32 frames = (u32) (durationMs * 30) / 1000u;

    if (frames == 0) {
        base->current = (u16) (((u8) targetVolume) << 8);
        base->step = 0;
    } else {
        u32 framesMinus1 = frames - 1;
        s32 delta = (s32) (((u8) targetVolume) << 8) - (s32) base->current;
        s32 absDelta = (delta < 0) ? -delta : delta;

        base->step = (u16) (((u32) absDelta + framesMinus1) / frames);
    }
    base->target = (u16) (((u8) targetVolume) << 8);
}
