#include <dolphin/types.h>
#include "game/fn_8004FE78.h"

extern f32 lbl_8029D858; /* real .sdata2 float constant - same symbol
                           * game/fn_8004FA08.c's own body stores into
                           * one of its own float fields; this function
                           * operates on the same "sub-object" field
                           * family (+0x44 float, +0x18 flags word). */

/**
 * @note Address: 0x8004FE78
 * @note Size: 0x40
 * @note Match: 92.50% (fuzzy)
 *
 * NonMatching: MWCC's own -O4 scheduler picks the opposite order for
 * the first pair of independent scalar loads (a->0x44 vs the pooled
 * constant) regardless of C source statement order (tried both
 * orderings, both compiled identically) - 2/16-instruction residual,
 * accepted as an honest scheduling tiebreak.
 *
 * If `a`'s own +0x44 float field is `> lbl_8029D858` (the same pooled
 * constant game/fn_8004FA08.c's own sub-object family uses), subtracts
 * `b` from it; if the result is then `<= lbl_8029D858`, sets bit 0x4
 * of `a`'s own +0x18 flags word and clamps +0x44 back to
 * `lbl_8029D858`. Always returns 1. Was previously unclaimed; no real
 * caller (direct `bl` or function-pointer table) found via static
 * analysis - may be reached via a still-unidentified indirect call.
 * Real struct/field names unconfirmed - kept as raw offsets.
 */
s32 fn_8004FE78(void *a, f32 b) {
    u8 *aB = (u8 *) a;
    f32 current = *(f32 *) (aB + 0x44);
    f32 threshold = lbl_8029D858;

    if (current > threshold) {
        *(f32 *) (aB + 0x44) -= b;

        if (*(f32 *) (aB + 0x44) <= threshold) {
            *(u16 *) (aB + 0x18) |= 4;
            *(f32 *) (aB + 0x44) = threshold;
        }
    }

    return 1;
}
