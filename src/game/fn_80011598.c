#include <dolphin/types.h>
#include "game/fn_80011598.h"
#include "game/GetIndexedElementPtr.h"

/**
 * @note Address: 0x80011598
 * @note Size: 0x8C
 * @note Match: 93.51% (fuzzy)
 *
 * NonMatching: pure register-allocation tiebreak (10/36-instruction
 * residual, exact instruction count match), accepted as honest.
 *
 * Given `a`'s own +0x74->+0x110 track struct (`tr`): reads a clamp
 * target index from `tr->0x7C` (a signed halfword) - if it's -1, uses
 * index 0 (unclamped indicator); otherwise clamps it to at most
 * `tr->0x80 - 1` (an unsigned halfword count), setting a "clamped"
 * flag if it had to reduce it. Looks up the (possibly clamped) index
 * via `MaybeGetIndexedElementPtr(tr->0x78, index)`, copies the
 * returned 12-byte record into `dest`, and returns the "clamped" flag
 * (1 if the index had to be reduced, 0 otherwise). Was previously
 * unclaimed; no real caller found via static analysis - may be
 * reached via a still-unidentified indirect call.
 */
s32 fn_80011598(s32 a, void *dest) {
    u8 *tr = *(void **) (*(u8 **) ((u8 *) a + 0x74) + 0x110);
    s32 idx;
    s32 clamped = 0;
    void *record;
    s32 w1, w0;

    if (*(s16 *) (tr + 0x7c) == -1) {
        idx = 0;
    } else {
        idx = *(s16 *) (tr + 0x7c);

        if (idx < *(u16 *) (tr + 0x80)) {
            /* no clamp needed */
        } else {
            idx = *(u16 *) (tr + 0x80) - 1;
            clamped = 1;
        }
    }

    record = MaybeGetIndexedElementPtr(*(void **) (tr + 0x78), idx);

    w1 = *(s32 *) ((u8 *) record + 4);
    w0 = *(s32 *) record;
    *(s32 *) dest = w0;
    *(s32 *) ((u8 *) dest + 4) = w1;
    *(s32 *) ((u8 *) dest + 8) = *(s32 *) ((u8 *) record + 8);

    return clamped;
}
