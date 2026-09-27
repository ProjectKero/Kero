#include <dolphin/types.h>
#include "game/TickChannelApproachValues.h"
#include "game/TickApproachIntegratorWidget.h"

/* Real signature confirmed via disasm: a 4-float "approach" integrator
 * (current@0, target@4, rate@8, threshold@0xC) - if |target-current| is
 * still past the threshold, nudges current toward target by rate and
 * returns TRUE; otherwise snaps current to target and returns FALSE.
 * Independently landed, TRUE 100%, at game/TickApproachIntegratorWidget.c. */

extern const f32 lbl_8029DEB4; /* 0.0f - the fixed-timestep loop threshold */
extern const f32 lbl_8029DEE8; /* 255.0f - UNORM8 color-channel scale, matches
                           * g_colorQuantizeScale255 in LevelStateUpdate.c */
extern const f32 lbl_8029DF44; /* ~0.033333f (1/30) - the fixed timestep size */

/**
 * @note Address: 0x8006CB7C
 * @note Size: 0x174
 * @note Match: 100% (fuzzy)
 *
 * Steps 3 independent accumulators forward by `dt` in fixed
 * `lbl_8029DF44` (~1/30s) increments, each running until its own
 * accumulator drops to `lbl_8029DEB4` (0.0f):
 * 1. Every tick, calls `TickApproachIntegratorWidget` on 5 approach-integrators (0x10
 *    bytes apart) in each of 9 groups (0x50 bytes apart) starting at
 *    `ctx+0x558` - a 9x5 grid of value-approach integrators.
 * 2. Every tick, calls `TickApproachIntegratorWidget` on 2 approach-integrators (0x10
 *    bytes apart) in each of 8 groups (0x20 bytes apart) starting at
 *    `ctx+0x828`.
 * 3. Every tick, calls `TickApproachIntegratorWidget` on 3 approach-integrators (0x10
 *    bytes apart) starting at `ctx+0x92C`, and after each call reads
 *    that integrator's own current value back out, scales it by
 *    `lbl_8029DEE8` (255.0f, the UNORM8 color-channel scale), and
 *    stores the truncated result as a byte into `ctx[0x928 + i]` -
 *    3 quantized RGB color-channel bytes derived from 3 smoothly-
 *    animated float channels.
 *
 * The outer `threshold`/`step`/`acc` locals must stay declared in
 * that order, and the 3rd block needs its own separate
 * `blockStep`/`blockThreshold` locals rather than reusing the outer
 * pair - both are load-bearing register-allocation constraints, not
 * style choices.
 */
void TickChannelApproachValues(void *ctx, f32 dt) {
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
            TickApproachIntegratorWidget((f32 *) (group + 0x00));
            TickApproachIntegratorWidget((f32 *) (group + 0x10));
            TickApproachIntegratorWidget((f32 *) (group + 0x20));
            TickApproachIntegratorWidget((f32 *) (group + 0x30));
            TickApproachIntegratorWidget((f32 *) (group + 0x40));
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
            TickApproachIntegratorWidget((f32 *) (group + 0x00));
            TickApproachIntegratorWidget((f32 *) (group + 0x10));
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
                TickApproachIntegratorWidget((f32 *) entry);
                base[0x928 + i] = (s8) (scale * *(f32 *) entry);
                entry += 0x10;
            }
            dt -= blockStep;
        }
    }
}
