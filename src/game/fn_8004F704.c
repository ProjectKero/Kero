#include <dolphin/types.h>

extern f32 lbl_8029D884;
extern f32 lbl_8029D888;

/**
 * @note Address: 0x8004F704
 * @note Size: 0x38
 *
 * Given a struct pointer (in the same field-layout family as
 * game/fn_8004F678.c's neighbors), if `field0 >= lbl_8029D884(0.8) * field4`,
 * recomputes `field_0x4c` as `(field4 - field0) / (lbl_8029D888(0.2) * field4)`.
 * Always returns 1. Real struct/field names are unconfirmed.
 *
 * True 100%.
 */
s32 fn_8004F704(void *self, void *data) {
    f32 *f = (f32 *) data;

    if (f[0] >= lbl_8029D884 * f[1]) {
        *(f32 *) ((u8 *) data + 0x4c) = (f[1] - f[0]) / (lbl_8029D888 * f[1]);
    }
    return 1;
}
