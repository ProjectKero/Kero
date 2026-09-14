#include <dolphin/types.h>
#include "game/fn_800AA430.h"
#include "game/fn_800AA480.h"
#include "game/fn_800AA4D4.h"
#include "game/fn_800AA528.h"
#include "game/fn_800AA57C.h"
#include "game/fn_800AA5C4.h"
#include "game/fn_800AA610.h"
#include "game/fn_800AA65C.h"

/**
 * @note Address: 0x800AA430
 * @note Size: 0x50
 * @note Match: 98.8%
 *
 * One of 8 real per-record-shape deserializer handlers reachable only
 * through game/sweep_data/sweep_data_8024B138.c's own `lbl_8024F9C0`
 * function-pointer table (see that file's own comment for the confirmed
 * indirect-call dispatch site). Copies 9 leading words (0x24 bytes) from
 * `src` into `dest`, then returns `src` advanced past them.
 *
 * NonMatching, 8 raw diffs, a pure register-choice tie on the (+0x0/+0x4)
 * and (+0xc/+0x10) word pairs (retail's real source evidently loads both
 * words of each pair before storing either, same shape reproduced here,
 * but which physical register holds which word didn't budge across
 * several declaration/evaluation-order permutations) - not chased
 * further. Same residual shape across all 8 siblings in this file.
 */
void *fn_800AA430(void *dest, void *src) {
    u8 *d = (u8 *) dest;
    u8 *s = (u8 *) src;
    u32 w0, w1;

    w1 = *(u32 *) (s + 0x4);
    w0 = *(u32 *) (s + 0x0);
    *(u32 *) (d + 0x0) = w0;
    *(u32 *) (d + 0x4) = w1;
    *(u32 *) (d + 0x8) = *(u32 *) (s + 0x8);
    w1 = *(u32 *) (s + 0x10);
    w0 = *(u32 *) (s + 0xC);
    *(u32 *) (d + 0xC) = w0;
    *(u32 *) (d + 0x10) = w1;
    *(u32 *) (d + 0x14) = *(u32 *) (s + 0x14);
    *(u32 *) (d + 0x18) = *(u32 *) (s + 0x18);
    *(u32 *) (d + 0x1C) = *(u32 *) (s + 0x1C);
    *(u32 *) (d + 0x20) = *(u32 *) (s + 0x20);

    return s + 0x24;
}

/**
 * @note Address: 0x800AA480
 * @note Size: 0x54
 * @note Match: 98.9%
 *
 * Sibling of fn_800AA430 (see that function's own comment for the shared
 * dispatch-table context and the residual register-choice tie). Copies
 * 8 leading words (0x20 bytes) from `src` into `dest`, zero-fills
 * `dest`'s own trailing +0x20/+0x22 halfwords, and returns `src`
 * advanced past the consumed bytes.
 */
void *fn_800AA480(void *dest, void *src) {
    u8 *d = (u8 *) dest;
    u8 *s = (u8 *) src;
    u32 w0, w1;

    w1 = *(u32 *) (s + 0x4);
    w0 = *(u32 *) (s + 0x0);
    *(u32 *) (d + 0x0) = w0;
    *(u32 *) (d + 0x4) = w1;
    *(u32 *) (d + 0x8) = *(u32 *) (s + 0x8);
    w1 = *(u32 *) (s + 0x10);
    w0 = *(u32 *) (s + 0xC);
    *(u32 *) (d + 0xC) = w0;
    *(u32 *) (d + 0x10) = w1;
    *(u32 *) (d + 0x14) = *(u32 *) (s + 0x14);
    *(u32 *) (d + 0x18) = *(u32 *) (s + 0x18);
    *(u32 *) (d + 0x1C) = *(u32 *) (s + 0x1C);
    *(u16 *) (d + 0x22) = 0;
    *(u16 *) (d + 0x20) = 0;

    return s + 0x20;
}

/**
 * @note Address: 0x800AA4D4
 * @note Size: 0x54
 * @note Match: 98.9%
 *
 * Sibling of fn_800AA430 (see that function's own comment for the shared
 * dispatch-table context and the residual register-choice tie). Copies
 * 7 leading words (0x1c bytes) from `src` into `dest`, zero-fills
 * `dest`'s own trailing +0x1c/+0x1e/+0x20/+0x22 halfwords, and returns
 * `src` advanced past the consumed bytes.
 */
void *fn_800AA4D4(void *dest, void *src) {
    u8 *d = (u8 *) dest;
    u8 *s = (u8 *) src;
    u32 w0, w1;

    w1 = *(u32 *) (s + 0x4);
    w0 = *(u32 *) (s + 0x0);
    *(u32 *) (d + 0x0) = w0;
    *(u32 *) (d + 0x4) = w1;
    *(u32 *) (d + 0x8) = *(u32 *) (s + 0x8);
    w1 = *(u32 *) (s + 0x10);
    w0 = *(u32 *) (s + 0xC);
    *(u32 *) (d + 0xC) = w0;
    *(u32 *) (d + 0x10) = w1;
    *(u32 *) (d + 0x14) = *(u32 *) (s + 0x14);
    *(u32 *) (d + 0x18) = *(u32 *) (s + 0x18);
    *(u16 *) (d + 0x22) = 0;
    *(u16 *) (d + 0x20) = 0;
    *(u16 *) (d + 0x1E) = 0;
    *(u16 *) (d + 0x1C) = 0;

    return s + 0x1C;
}

/**
 * @note Address: 0x800AA528
 * @note Size: 0x54
 * @note Match: 98.9%
 *
 * Sibling of fn_800AA430 (see that function's own comment for the shared
 * dispatch-table context and the residual register-choice tie). Copies
 * 6 leading words (0x18 bytes) from `src` into `dest`, zero-fills
 * `dest`'s own trailing +0x18..+0x22 halfwords, and returns `src`
 * advanced past the consumed bytes.
 */
void *fn_800AA528(void *dest, void *src) {
    u8 *d = (u8 *) dest;
    u8 *s = (u8 *) src;
    u32 w0, w1;

    w1 = *(u32 *) (s + 0x4);
    w0 = *(u32 *) (s + 0x0);
    *(u32 *) (d + 0x0) = w0;
    *(u32 *) (d + 0x4) = w1;
    *(u32 *) (d + 0x8) = *(u32 *) (s + 0x8);
    w1 = *(u32 *) (s + 0x10);
    w0 = *(u32 *) (s + 0xC);
    *(u32 *) (d + 0xC) = w0;
    *(u32 *) (d + 0x10) = w1;
    *(u32 *) (d + 0x14) = *(u32 *) (s + 0x14);
    *(u16 *) (d + 0x22) = 0;
    *(u16 *) (d + 0x20) = 0;
    *(u16 *) (d + 0x1E) = 0;
    *(u16 *) (d + 0x1C) = 0;
    *(u16 *) (d + 0x1A) = 0;
    *(u16 *) (d + 0x18) = 0;

    return s + 0x18;
}

/**
 * @note Address: 0x800AA57C
 * @note Size: 0x48
 * @note Match: 98.7%
 *
 * Sibling of fn_800AA430 (see that function's own comment for the shared
 * dispatch-table context and the residual register-choice tie). Copies
 * 5 leading words straight through
 * (+0x0..+0x10), then 3 more words shifted 4 bytes forward in `dest`
 * (`src`'s own +0x14/+0x18/+0x1c land at `dest`'s own +0x18/+0x1c/+0x20)
 * - `dest`'s own +0x14 is a genuine gap, never written by this handler.
 * Returns `src` advanced past the consumed bytes.
 */
void *fn_800AA57C(void *dest, void *src) {
    u8 *d = (u8 *) dest;
    u8 *s = (u8 *) src;
    u32 w0, w1;

    w1 = *(u32 *) (s + 0x4);
    w0 = *(u32 *) (s + 0x0);
    *(u32 *) (d + 0x0) = w0;
    *(u32 *) (d + 0x4) = w1;
    *(u32 *) (d + 0x8) = *(u32 *) (s + 0x8);
    w1 = *(u32 *) (s + 0x10);
    w0 = *(u32 *) (s + 0xC);
    *(u32 *) (d + 0xC) = w0;
    *(u32 *) (d + 0x10) = w1;
    *(u32 *) (d + 0x18) = *(u32 *) (s + 0x14);
    *(u32 *) (d + 0x1C) = *(u32 *) (s + 0x18);
    *(u32 *) (d + 0x20) = *(u32 *) (s + 0x1C);

    return s + 0x20;
}

/**
 * @note Address: 0x800AA5C4
 * @note Size: 0x4C
 * @note Match: 98.7%
 *
 * Sibling of fn_800AA430 (see that function's own comment for the shared
 * dispatch-table context and the residual register-choice tie). Copies
 * 5 leading words straight through
 * (+0x0..+0x10), then 2 more words shifted 4 bytes forward in `dest`
 * (`src`'s own +0x14/+0x18 land at `dest`'s own +0x18/+0x1c, leaving
 * `dest`'s own +0x14 unwritten like fn_800AA57C above), zero-fills
 * `dest`'s own trailing +0x20/+0x22 halfwords, and returns `src`
 * advanced past the consumed bytes.
 */
void *fn_800AA5C4(void *dest, void *src) {
    u8 *d = (u8 *) dest;
    u8 *s = (u8 *) src;
    u32 w0, w1;

    w1 = *(u32 *) (s + 0x4);
    w0 = *(u32 *) (s + 0x0);
    *(u32 *) (d + 0x0) = w0;
    *(u32 *) (d + 0x4) = w1;
    *(u32 *) (d + 0x8) = *(u32 *) (s + 0x8);
    w1 = *(u32 *) (s + 0x10);
    w0 = *(u32 *) (s + 0xC);
    *(u32 *) (d + 0xC) = w0;
    *(u32 *) (d + 0x10) = w1;
    *(u32 *) (d + 0x18) = *(u32 *) (s + 0x14);
    *(u32 *) (d + 0x1C) = *(u32 *) (s + 0x18);
    *(u16 *) (d + 0x22) = 0;
    *(u16 *) (d + 0x20) = 0;

    return s + 0x1C;
}

/**
 * @note Address: 0x800AA610
 * @note Size: 0x4C
 * @note Match: 98.7%
 *
 * Sibling of fn_800AA430 (see that function's own comment for the shared
 * dispatch-table context and the residual register-choice tie). Copies
 * 5 leading words straight through
 * (+0x0..+0x10), then 1 more word shifted 4 bytes forward in `dest`
 * (`src`'s own +0x14 lands at `dest`'s own +0x18, leaving `dest`'s own
 * +0x14 unwritten like fn_800AA57C above), zero-fills `dest`'s own
 * trailing +0x1c..+0x22 halfwords, and returns `src` advanced past the
 * consumed bytes.
 */
void *fn_800AA610(void *dest, void *src) {
    u8 *d = (u8 *) dest;
    u8 *s = (u8 *) src;
    u32 w0, w1;

    w1 = *(u32 *) (s + 0x4);
    w0 = *(u32 *) (s + 0x0);
    *(u32 *) (d + 0x0) = w0;
    *(u32 *) (d + 0x4) = w1;
    *(u32 *) (d + 0x8) = *(u32 *) (s + 0x8);
    w1 = *(u32 *) (s + 0x10);
    w0 = *(u32 *) (s + 0xC);
    *(u32 *) (d + 0xC) = w0;
    *(u32 *) (d + 0x10) = w1;
    *(u32 *) (d + 0x18) = *(u32 *) (s + 0x14);
    *(u16 *) (d + 0x22) = 0;
    *(u16 *) (d + 0x20) = 0;
    *(u16 *) (d + 0x1E) = 0;
    *(u16 *) (d + 0x1C) = 0;

    return s + 0x18;
}

/**
 * @note Address: 0x800AA65C
 * @note Size: 0x4C
 * @note Match: 98.7%
 *
 * Sibling of fn_800AA430 (see that function's own comment for the shared
 * dispatch-table context and the residual register-choice tie). Copies
 * 5 leading words (+0x0..+0x10) - `src`
 * is never read past +0x10, so `dest`'s own +0x14 stays unwritten same
 * as fn_800AA57C/fn_800AA5C4/fn_800AA610 above, just without the shift
 * since there's no trailing field left to shift down. Zero-fills
 * `dest`'s own trailing +0x18..+0x22 halfwords, and returns `src`
 * advanced past the consumed bytes.
 */
void *fn_800AA65C(void *dest, void *src) {
    u8 *d = (u8 *) dest;
    u8 *s = (u8 *) src;
    u32 w0, w1;

    w1 = *(u32 *) (s + 0x4);
    w0 = *(u32 *) (s + 0x0);
    *(u32 *) (d + 0x0) = w0;
    *(u32 *) (d + 0x4) = w1;
    *(u32 *) (d + 0x8) = *(u32 *) (s + 0x8);
    w1 = *(u32 *) (s + 0x10);
    w0 = *(u32 *) (s + 0xC);
    *(u32 *) (d + 0xC) = w0;
    *(u32 *) (d + 0x10) = w1;
    *(u16 *) (d + 0x22) = 0;
    *(u16 *) (d + 0x20) = 0;
    *(u16 *) (d + 0x1E) = 0;
    *(u16 *) (d + 0x1C) = 0;
    *(u16 *) (d + 0x1A) = 0;
    *(u16 *) (d + 0x18) = 0;

    return s + 0x14;
}
