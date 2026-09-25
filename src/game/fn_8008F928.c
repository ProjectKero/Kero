#include <dolphin/types.h>
#include "game/fn_8008F928.h"

/**
 * @note Address: 0x8008F928
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Byte-identical twin of game/fn_80050F5C.c's own function (same
 * instruction sequence, confirmed via disasm) - accumulates a 2D delta
 * from `a`'s own +0x38/+0x40 (an x/z-style position pair) against `b`'s
 * own +0x0/+0x8 fields into `out`'s own +0x0/+0x8 fields: `out->0 +=
 * b->8 - a->0x40`, `out->8 -= b->0 - a->0x38`. Was previously
 * unclaimed; 4 real call sites confirmed (0x800885f0 and 3 siblings),
 * all themselves still fully unclaimed. Real struct/field names
 * unconfirmed - kept as raw offsets.
 */
void fn_8008F928(void *a, void *b, void *out) {
    u8 *aB = (u8 *) a;
    u8 *bB = (u8 *) b;
    u8 *outB = (u8 *) out;
    f32 dz = *(f32 *) (bB + 0) - *(f32 *) (aB + 0x38);

    *(f32 *) (outB + 0) += *(f32 *) (bB + 8) - *(f32 *) (aB + 0x40);
    *(f32 *) (outB + 8) -= dz;
}
