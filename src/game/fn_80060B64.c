#include <dolphin/types.h>

extern f32 lbl_8029DBF0;
extern f32 lbl_8029DC18;

/**
 * @note Address: 0x80060B64
 * @note Size: 0x30
 *
 * Initializes `a->0x74`'s own +0x2c/+0x2e u16 fields to `c`/`d` and
 * +0x34 to `x`. Computes +0x30 as `y`, unless `y - x` is below a
 * threshold (lbl_8029DBF0), in which case +0x30 becomes
 * `lbl_8029DC18 + x` instead - a minimum-gap clamp between the two
 * float values. Real struct/field names unconfirmed; sole confirmed
 * caller fn_8002E054 (still unclaimed itself).
 *
 * NonMatching, 3/12 raw diffs: logic/values fully correct (identical
 * instruction sequence otherwise). Pure f0/f3 register-letter tie-
 * break on the `gap`/`threshold` temporaries - every declaration/
 * assignment ordering tried here reproduces the same swap.
 */
void fn_80060B64(void *a, u16 c, u16 d, f32 x, f32 y) {
    u8 *sub = *(u8 **) ((u8 *) a + 0x74);
    f32 gap = y - x;
    f32 threshold = lbl_8029DBF0;

    *(u16 *) (sub + 0x2c) = c;
    *(u16 *) (sub + 0x2e) = d;
    *(f32 *) (sub + 0x34) = x;
    if (gap < threshold) {
        y = lbl_8029DC18 + x;
    }
    *(f32 *) (sub + 0x30) = y;
}
