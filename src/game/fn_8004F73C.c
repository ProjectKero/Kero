#include <dolphin/types.h>
#include "game/fn_8004F73C.h"
#include "game/SharedConstants.h"
#include "game/MTRandomFloat.h"

extern const f32 lbl_8029D88C;
extern const f32 lbl_8029D890;

/**
 * @note Address: 0x8004F73C
 * @note Size: 0xA8
 * @note Match: 89.36% (fuzzy)
 *
 * NonMatching: same +0xA0 copy register/load-grouping tiebreak
 * documented in game/fn_8004F99C.c (retail keeps `other` in r4;
 * MWCC here picks r3 regardless of source statement order - tried
 * hoisting the loads into named temporaries, which only made the
 * residual worse) plus the same MTRandomFloat()-vs-pool scheduling
 * tie - 12/44-instruction residual, accepted as an honest tiebreak.
 *
 * If `a`'s own +0x44 float field is > `lbl_8029D858` (same sub-object
 * family/constant as game/fn_8004FE78.c's own function), subtracts
 * `b`; if the result is then <= that constant, sets bit 0x4 of `a`'s
 * own +0x18 flags word - same shape as game/fn_8004F99C.c so far. If
 * `a`'s own +0xA0 pointer is non-NULL, copies its own +0x38/+0x3C/
 * +0x40 words into `a`'s own +0x88/+0x8C/+0x90 (same raw word copy as
 * fn_8004F99C). Then, unlike fn_8004F99C, fills `a`'s own +0x74 float
 * with a random value (`MTRandomFloat() * lbl_8029D890 * lbl_8029D88C`)
 * and negates `a`'s own +0x78 float. Always returns 1. Was previously
 * unclaimed, address-contiguous right before game/fn_8004F7E4.c; no
 * real caller found via static analysis. Real struct/field names and
 * function name unconfirmed - kept as raw offsets.
 */
s32 fn_8004F73C(void *a, f32 b) {
    u8 *aB = (u8 *) a;
    f32 current = *(f32 *) (aB + 0x44);
    f32 threshold = lbl_8029D858;
    u8 *other;

    if (current > threshold) {
        *(f32 *) (aB + 0x44) -= b;

        if (*(f32 *) (aB + 0x44) <= threshold) {
            *(u16 *) (aB + 0x18) |= 4;
        }
    }

    other = *(void **) (aB + 0xa0);
    if (other != NULL) {
        *(s32 *) (aB + 0x88) = *(s32 *) (other + 0x38);
        *(s32 *) (aB + 0x8c) = *(s32 *) (other + 0x3c);
        *(s32 *) (aB + 0x90) = *(s32 *) (other + 0x40);
    }

    *(f32 *) (aB + 0x74) = lbl_8029D88C * (lbl_8029D890 * MTRandomFloat());
    *(f32 *) (aB + 0x78) = -*(f32 *) (aB + 0x78);

    return 1;
}
