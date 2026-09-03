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
 * TRUE 100%. Was a pure f0/f3 register-letter tie-break on the
 * `gap`/`threshold` temporaries (3/12 raw diffs) that no plain
 * declaration/assignment reordering could resolve. A decomp-permuter
 * search (tools/permuter_work/fn_80060B64) found the real fix: declare
 * `threshold` before `gap`, insert a no-op `if ((sub && sub) && sub) {}`
 * after the first store, and route the `x` store through an
 * otherwise-unused alias pointer (`dest`) instead of writing through
 * `sub + 0x34` directly - three unrelated-looking perturbations that
 * together retarget the allocator onto retail's f3=gap/f0=threshold
 * choice. Verified 0/12 instruction mismatches.
 */
void fn_80060B64(void *a, u16 c, u16 d, f32 x, f32 y) {
    u8 *sub = *(u8 **) ((u8 *) a + 0x74);
    f32 threshold = lbl_8029DBF0;
    f32 gap = y - x;
    u8 *dest;

    *(u16 *) (sub + 0x2c) = c;
    if ((sub && sub) && sub) {
    }
    *(u16 *) (sub + 0x2e) = d;
    *(f32 *) (dest = sub + 0x34) = x;
    if (gap < threshold) {
        y = lbl_8029DC18 + x;
    }
    *(f32 *) (sub + 0x30) = y;
}
