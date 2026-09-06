#include <dolphin/types.h>
#include "game/MaybeTickChannelApproachValues.h"

/* Real signature confirmed via disasm: a 4-float "approach" integrator
 * (current@0, target@4, rate@8, threshold@0xC) - if |target-current| is
 * still past the threshold, nudges current toward target by rate and
 * returns TRUE; otherwise snaps current to target and returns FALSE. Not
 * independently landed yet (0x48 bytes, unclaimed). */
extern s32 fn_800699A8(f32 *approach);

extern f32 lbl_8029DEB4; /* 0.0f - the fixed-timestep loop threshold */
extern f32 lbl_8029DEE8; /* 255.0f - UNORM8 color-channel scale, matches
                           * g_colorQuantizeScale255 in LevelStateUpdate.c */
extern f32 lbl_8029DF44; /* ~0.033333f (1/30) - the fixed timestep size */

/**
 * @note Address: 0x8006CB7C
 * @note Size: 0x174
 *
 * Called `fn_8006CB7C(ctx + 0x808, dt)` from LevelStateUpdate.c as one of
 * the actor manager's own per-frame ticks (alongside `fn_800AD144`/
 * `fn_8008A758`) - real name/purpose beyond the mechanics below
 * unconfirmed.
 *
 * Steps 3 independent accumulators forward by `dt` in fixed
 * `lbl_8029DF44` (~1/30s) increments, each running until its own
 * accumulator drops to `lbl_8029DEB4` (0.0f):
 * 1. Every tick, calls `fn_800699A8` on 5 approach-integrators (0x10
 *    bytes apart) in each of 9 groups (0x50 bytes apart) starting at
 *    `ctx+0x558` - a 9x5 grid of value-approach integrators.
 * 2. Every tick, calls `fn_800699A8` on 2 approach-integrators (0x10
 *    bytes apart) in each of 8 groups (0x20 bytes apart) starting at
 *    `ctx+0x828`.
 * 3. Every tick, calls `fn_800699A8` on 3 approach-integrators (0x10
 *    bytes apart) starting at `ctx+0x92C`, and after each call reads
 *    that integrator's own current value (offset 0) back out, scales it
 *    by `lbl_8029DEE8` (255.0f, the same UNORM8 color-channel scale
 *    confirmed elsewhere as `g_colorQuantizeScale255`), and stores the
 *    truncated result as a byte into `ctx[0x928 + i]` - almost certainly
 *    3 quantized RGB (or similar) color-channel bytes derived from 3
 *    smoothly-animated float channels.
 *
 * CORRECTED 2026-09-03: a landing agent's "TRUE 100%" claim was verified
 * false (83 real raw_bytes_match diffs, a 32-byte length mismatch) -
 * re-flagged NonMatching.
 *
 * INVESTIGATED 2026-09-06: found and fixed the real 32-byte gap (69.16% ->
 * 99.46% fuzzy match). Root cause: `lbl_8029DF44`/`lbl_8029DEB4` were
 * referenced directly from the globals inside each `while` condition/
 * decrement, so MWCC re-loaded them from memory on every use instead of
 * caching them - retail loads each constant ONCE per loop into its own
 * callee-saved float register (`f29`/`f30`) and reuses it for the whole
 * loop, needing 4 saved FPRs (f28-f31) where the naive version only
 * needed 2, accounting for the missing 8 prologue/epilogue save/restore
 * instructions (32 bytes exactly). Fixed by introducing real `step`/
 * `threshold` locals assigned once per loop from the globals, matching
 * retail's own caching. Also matched declaration-order-driven instruction
 * scheduling (the loop counter's `i = 0` must be assigned before the
 * pointer local, not via the `for` statement's own init clause) to close
 * a further few words.
 *
 * TRUE 100% (confirmed via direct instruction-byte comparison). Two more
 * register-tie-break fixes closed the remaining gap: (1) the outer
 * `threshold`/`step`/`acc` locals are now declared in that order (not
 * `acc`/`step`/`threshold`) - MWCC's register allocator keys the physical
 * FPR assignment for the first loop off DECLARATION order, independent of
 * the assignment-statement order below; (2) the 3rd block's step/threshold
 * are their own fresh `blockStep`/`blockThreshold` locals rather than
 * reusing the outer `step`/`threshold` - reusing the shared locals always
 * put `step` in f31 and `threshold` in f30 regardless of statement order,
 * while retail (and this block specifically) wants the opposite pairing
 * (f30/f31); giving the 3rd block its own distinctly-named locals let
 * MWCC assign them independently of the first two blocks' shared pair.
 */
void MaybeTickChannelApproachValues(void *ctx, f32 dt) {
    u8 *base = (u8 *) ctx;
    f32 threshold;
    f32 step;
    f32 acc;

    acc = dt;
    step = lbl_8029DF44;
    threshold = lbl_8029DEB4;
    while (acc > threshold) {
        s32 i = 0;
        u8 *group = base + 0x558;

        for (; i < 9; i++) {
            fn_800699A8((f32 *) (group + 0x00));
            fn_800699A8((f32 *) (group + 0x10));
            fn_800699A8((f32 *) (group + 0x20));
            fn_800699A8((f32 *) (group + 0x30));
            fn_800699A8((f32 *) (group + 0x40));
            group += 0x50;
        }
        acc -= step;
    }

    acc = dt;
    step = lbl_8029DF44;
    threshold = lbl_8029DEB4;
    while (acc > threshold) {
        s32 i = 0;
        u8 *group = base + 0x828;

        for (; i < 8; i++) {
            fn_800699A8((f32 *) (group + 0x00));
            fn_800699A8((f32 *) (group + 0x10));
            group += 0x20;
        }
        acc -= step;
    }

    {
        f32 scale = lbl_8029DEE8;
        f32 blockStep = lbl_8029DF44;
        f32 blockThreshold = lbl_8029DEB4;
        while (dt > blockThreshold) {
            s32 i = 0;
            u8 *entry = base + 0x92C;

            for (; i < 3; i++) {
                fn_800699A8((f32 *) entry);
                base[0x928 + i] = (s8) (scale * *(f32 *) entry);
                entry += 0x10;
            }
            dt -= blockStep;
        }
    }
}
