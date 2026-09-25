#include <dolphin/types.h>
#include "game/fn_8006DE18.h"
#include "game/fn_8006DD84.h"

extern void fn_80066EA8(s32 a, s32 b);
extern void *g_levelData;
extern const f32 kExtraDataGroupZero;

/**
 * @note Address: 0x8006DD84
 * @note Size: 0x94
 * @note Match: 96.62% (fuzzy)
 *
 * NonMatching: D-form-vs-indexed-addressing tiebreak on the final
 * self-indexed halfword read (3/37-instruction residual), accepted
 * as honest.
 *
 * Given `a`'s own struct: if `a[2]` (a signed byte) is not -1 (i.e.
 * was previously initialized to something else), resets it: sets
 * `a[1] = -1`, `a[0x38] = 0.0f`, `a[2] = 0`, `a[3] = 4`. Then
 * unconditionally sets `a[2] = 0`, `a[3] = 1`. Reads the current
 * level's own per-player record (`g_levelData`, indexed by a global
 * player-index byte at `+0xe`, 0xA0-byte stride) and copies its own
 * `+0x91` byte into `a[1]`. Finally reads a halfword from `a`'s own
 * self-indexed array (`a + a[0]*2 + 2`, i.e. `a[0]` is itself an
 * index into a halfword array embedded in the same struct) and
 * forwards it to `fn_80066EA8(b, thatHalfword)`. Was previously
 * unclaimed; no real caller found via static analysis - may be
 * reached via a still-unidentified indirect call. Real struct/field
 * names unconfirmed - kept as raw offsets.
 */
void fn_8006DD84(s32 a, s32 b) {
    u8 *aB = (u8 *) a;
    u8 *lvl;
    s8 idx;

    if ((s8) aB[2] != -1) {
        *(s8 *) (aB + 1) = -1;
        *(f32 *) (aB + 0x38) = kExtraDataGroupZero;
        aB[2] = 0;
        aB[3] = 4;
    }

    aB[2] = 0;
    aB[3] = 1;

    lvl = *(u8 **) &g_levelData;
    lvl = lvl + lvl[0xe] * 0xa0;
    aB[1] = lvl[0x91];

    idx = (s8) aB[0];
    {
        u8 *elem = aB + idx * 2;
        fn_80066EA8(b, *(s16 *) (elem + 2));
    }
}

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
