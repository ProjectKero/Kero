#include <dolphin/types.h>

extern const f32 kTwoPointFive;
extern const f32 kZeroPointFiveInitDefault;
extern const f32 kThreePointEight;
extern const f32 kNegativeTenDegreesInRadians;

/**
 * @note Address: 0x800BDA6C
 * @note Size: 0x3C
 * @note Match: 100%
 *
 * Init-style setter, same family as fn_800BCBF8 (game/fn_800BCBF8.c):
 * +0x300=0 (s32), +0x340/+0x344/+0x33c=kThreePointEight (shared register
 * across all 3 stores), +0x334/+0x338=kNegativeTenDegreesInRadians
 * (shared register), +0x348=kTwoPointFive (shared with fn_800BCBF8),
 * +0x34c=kZeroPointFiveInitDefault (shared with fn_800BCBF8), +0x2f1=0
 * (s8). Real struct/field names unconfirmed; no caller found yet.
 *
 * TRUE 100% - found via m2c_sweep automated scan; the only fix needed
 * was referencing the real named float constants instead of m2c's bare
 * literals.
 */
void fn_800BDA6C(void *arg0) {
    u8 *base = (u8 *) arg0;

    *(s32 *) (base + 0x300) = 0;
    *(f32 *) (base + 0x340) = kThreePointEight;
    *(f32 *) (base + 0x344) = kThreePointEight;
    *(f32 *) (base + 0x33c) = kThreePointEight;
    *(f32 *) (base + 0x334) = kNegativeTenDegreesInRadians;
    *(f32 *) (base + 0x338) = kNegativeTenDegreesInRadians;
    *(f32 *) (base + 0x348) = kTwoPointFive;
    *(f32 *) (base + 0x34c) = kZeroPointFiveInitDefault;
    *(s8 *) (base + 0x2f1) = 0;
}
