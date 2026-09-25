#include <dolphin/types.h>
#include "game/fn_80050F5C.h"

/**
 * @note Address: 0x80050F5C
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Accumulates a 2D delta from `a`'s own +0x38/+0x40 (an x/z-style
 * position pair) against `b`'s own +0x0/+0x8 fields into `out`'s own
 * +0x0/+0x8 fields: `out->0 += b->8 - a->0x40`, `out->8 -= b->0 -
 * a->0x38`. Was previously unclaimed; 6 real call sites confirmed
 * (0x80089300 and 5 siblings), all themselves still fully unclaimed.
 * Real struct/field names unconfirmed - kept as raw offsets.
 */
void fn_80050F5C(void *a, void *b, void *out) {
    u8 *aB = (u8 *) a;
    u8 *bB = (u8 *) b;
    u8 *outB = (u8 *) out;
    f32 dz = *(f32 *) (bB + 0) - *(f32 *) (aB + 0x38);

    *(f32 *) (outB + 0) += *(f32 *) (bB + 8) - *(f32 *) (aB + 0x40);
    *(f32 *) (outB + 8) -= dz;
}
