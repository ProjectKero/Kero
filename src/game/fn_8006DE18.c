#include <dolphin/types.h>
#include "game/fn_8006DE18.h"

/**
 * @note Address: 0x8006DE18
 * @note Size: 0x4C
 * @note Match: 80.26%
 *
 * Appends one entry to a small event queue at `ctx` (reset/initialized
 * by game/fn_8006DE64.c): `ctx[0]` is a counter indexing 3 separate
 * struct-of-arrays fields - a u16 array at `+4` (stride 2), an f32
 * array at `+0x10` (stride 4), and an s32 array at `+0x24` (stride 4) -
 * written from `b`, `a`, and `c` respectively, then increments the
 * counter.
 *
 * NonMatching: logic/offsets fully confirmed, byte-length identical -
 * remaining gap is the same combined-offset-indexed-store addressing-
 * mode tie already documented for fn_800A62B4/fn_8011BFE4.
 */
void fn_8006DE18(void *ctx, s32 b, s32 c, f32 a) {
    s8 idx = *(s8 *) ctx;

    *(f32 *) ((u8 *) ctx + idx * 4 + 0x10) = a;
    idx = *(s8 *) ctx;
    *(u16 *) ((u8 *) ctx + idx * 2 + 4) = (u16) b;
    idx = *(s8 *) ctx;
    *(s32 *) ((u8 *) ctx + idx * 4 + 0x24) = c;
    *(u8 *) ctx = *(u8 *) ctx + 1;
}
