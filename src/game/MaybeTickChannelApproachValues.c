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
 * false (83 real raw_bytes_match diffs against a freshly-built retail
 * ground-truth object, our compiled size 372 bytes vs retail's real 340
 * bytes - a 32-byte length mismatch) - re-flagged NonMatching, not
 * re-investigated further this pass.
 */
void MaybeTickChannelApproachValues(void *ctx, f32 dt) {
    u8 *base = (u8 *) ctx;
    f32 acc;

    acc = dt;
    while (acc > lbl_8029DEB4) {
        s32 i;
        u8 *group = base + 0x558;

        for (i = 0; i < 9; i++) {
            fn_800699A8((f32 *) (group + 0x00));
            fn_800699A8((f32 *) (group + 0x10));
            fn_800699A8((f32 *) (group + 0x20));
            fn_800699A8((f32 *) (group + 0x30));
            fn_800699A8((f32 *) (group + 0x40));
            group += 0x50;
        }
        acc -= lbl_8029DF44;
    }

    acc = dt;
    while (acc > lbl_8029DEB4) {
        s32 i;
        u8 *group = base + 0x828;

        for (i = 0; i < 8; i++) {
            fn_800699A8((f32 *) (group + 0x00));
            fn_800699A8((f32 *) (group + 0x10));
            group += 0x20;
        }
        acc -= lbl_8029DF44;
    }

    while (dt > lbl_8029DEB4) {
        s32 i;
        u8 *entry = base + 0x92C;

        for (i = 0; i < 3; i++) {
            fn_800699A8((f32 *) entry);
            base[0x928 + i] = (s8) (lbl_8029DEE8 * *(f32 *) entry);
            entry += 0x10;
        }
        dt -= lbl_8029DF44;
    }
}
