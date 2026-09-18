#include <dolphin/types.h>

extern const f32 kZeroInitDefault;
extern const f32 kOnePointFive;
extern const f32 kNegativeThirtyDegreesInRadians;
extern const f32 kTwoPointFive;
extern const f32 kZeroPointFiveInitDefault;

/**
 * @note Address: 0x800BCBF8
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Init-style setter: +0x33c=kOnePointFive, +0x334=kNegativeThirtyDegreesInRadians,
 * +0x348=kTwoPointFive, +0x34c=kZeroPointFiveInitDefault, +0x300=arg1 (s32),
 * +0x2f4/+0x2fc=kZeroInitDefault, +0x2f8=kZeroPointFiveInitDefault,
 * +0x2f0=0x11 (u8/s8). Real struct/field names unconfirmed; no caller
 * found yet.
 */
void fn_800BCBF8(void *arg0, s32 arg1) {
    u8 *base = (u8 *) arg0;

    *(f32 *) (base + 0x33c) = kOnePointFive;
    *(f32 *) (base + 0x334) = kNegativeThirtyDegreesInRadians;
    *(f32 *) (base + 0x348) = kTwoPointFive;
    *(f32 *) (base + 0x34c) = kZeroPointFiveInitDefault;
    *(s32 *) (base + 0x300) = arg1;
    *(f32 *) (base + 0x2f4) = kZeroInitDefault;
    *(f32 *) (base + 0x2f8) = kZeroPointFiveInitDefault;
    *(f32 *) (base + 0x2fc) = kZeroInitDefault;
    *(s8 *) (base + 0x2f0) = 0x11;
}
