#include <dolphin/types.h>

/**
 * @note Address: 0x80115730
 * @note Size: 0xF4
 * @note Match: 90.98% (fuzzy)
 *
 * Called identically from BuildDspCommandBuffer.c at every "old/new value"
 * site (pitch/volume/pan-style s16 deltas): given a *current* u16 value
 * (`current`) and a *target* u16 value (`target`), if they already match,
 * clears `*changed` and returns 0. Otherwise looks at the signed
 * difference: a difference of [0x20, 0xA0) counts as `step = diff/32`
 * "big" 32-unit steps taken toward the target (current += step*32,
 * *changed = 1); a difference of (-0xA0, -0x20] does the mirror image
 * (current -= step*32, *changed = 0xFFFF i.e. -1 as s16 - "big step,
 * decreasing" vs "big step, increasing"). Either way, if step >= 5 it
 * also OR's `mask` into `bits[step]` - `bits` is the same shared 5-entry
 * array (`sp10arr` in BuildDspCommandBuffer.c) every call site at a given
 * "task" passes, so this accumulates "which big step buckets changed"
 * across all 9 pitch/volume/pan fields for that task in one shared
 * bitfield array. For any other difference (small deltas, or already at
 * the target and target==0) - when target==0 AND diff is small negative
 * (close to zero from below) - snaps both `*out` (a third u16, usually
 * the same struct's own another field) and `current` to exactly 0.
 * Every other "small diff" case just clears `*changed` and returns 0
 * without touching `current`/`*out`.
 *
 * NonMatching (raw_bytes_match: ~30/67 instructions differ, real
 * length 260 vs our 244) - real logic/branch structure 100% confirmed
 * against ground-truth disasm, including 2 real signature fixes found
 * this way: `mask` is s16 not s32 (retail sign-extends it with `extsh`
 * before OR'ing), and the shared per-step bitfield array is read signed
 * (`lha`). The remaining gap is retail keeping a fully separate, byte-
 * identical 4-instruction "*changed = 0; return 0;" epilogue at BOTH the
 * "already at target" early-out and the final "small diff" fallthrough,
 * where our compile's identical-code-folding collapses them into one
 * shared tail (reached via an extra branch) - every source variant tried
 * (different equality-check operand order, hoisting, an intermediate
 * local for the bitfield OR) still gets folded; a genuine MWCC -O4
 * block-merging tie, not chased further this session.
 */
s32 MaybeAccumulateRampFieldChangedBit(u16 *out, u16 *changed, u16 *current, u16 target, s16 *bits, s16 mask) {
    s16 diff;

    if (*current == target) {
        *changed = 0;
        return 0;
    }

    diff = (s16) target - (s16) *current;

    if (diff >= 0x20 && diff < 0xA0) {
        s16 step = (s16) (diff >> 5);
        if (step >= 5) {
            s16 val = bits[step];
            bits[step] = val | mask;
        }
        *changed = 1;
        *current += step << 5;
        return 1;
    }

    if (diff <= -0x20 && diff > -0xA0) {
        s16 step = (s16) (-diff >> 5);
        if (step >= 5) {
            s16 val = bits[step];
            bits[step] = val | mask;
        }
        *changed = (u16) -1;
        *current -= step << 5;
        return 1;
    }

    if (target == 0 && diff > -0x20) {
        *current = 0;
        *out = 0;
    }

    *changed = 0;
    return 0;
}
