#include <dolphin/types.h>
#include "game/MusicStreamState.h"

/**
 * @note Address: 0x800CD9C0
 * @note Size: 0x68
 * @note Match: 95.19% (fuzzy)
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
 * confirmed: game/ForwardTwoValues35Target.c's ForwardToSetMusicStreamVolumeRamp (the
 * target of OpSetMusicStreamVolumeRamp, an actor-event opcode) forwards its
 * own 2 argSlot values here unchanged - an earlier pass had
 * mischaracterized both as dead/ignored (see that file's own doc
 * comment for the correction). Real struct/field names beyond what's
 * cited above are unconfirmed.
 *
 * NonMatching: register numbering only (which register holds the cached
 * `g_musicStreamState` base and which `frames`). The step's delta uses
 * `targetVolume << 8` unmasked, unlike the two stores of the Q8 value.
 */
void SetMusicStreamVolumeRamp(s32 targetVolume, s32 durationMs) {
    MusicStreamState *base = &g_musicStreamState;
    u32 frames = (u32) (durationMs * 30) / 1000u;

    if (frames == 0) {
        base->current = (u16) (((u8) targetVolume) << 8);
        base->step = 0;
    } else {
        u32 framesMinus1 = frames - 1;
        s32 delta = (targetVolume << 8) - (s32) base->current;
        s32 absDelta = (delta < 0) ? -delta : delta;

        base->step = (u16) (((u32) absDelta + framesMinus1) / frames);
    }
    base->target = (u16) (((u8) targetVolume) << 8);
}
