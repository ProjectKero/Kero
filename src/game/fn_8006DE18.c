#include <dolphin/types.h>
#include "game/fn_8006DE18.h"

/**
 * @note Address: 0x8006DE18
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Appends one entry to the timed-event log at `ctx` (see
 * game/TimedEventLog3C.h): `ctx->counter` indexes 3 parallel arrays
 * (`shorts`/`floats`/`longs`), written from `b`/`a`/`c` respectively,
 * then increments.
 */
void fn_8006DE18(TimedEventLog3C *ctx, s32 b, s32 c, f32 a) {
    s8 idx = ctx->counter;

    ctx->floats[idx] = a;
    idx = ctx->counter;
    ctx->shorts[idx] = (u16) b;
    idx = ctx->counter;
    ctx->longs[idx] = c;
    ctx->counter = ctx->counter + 1;
}
