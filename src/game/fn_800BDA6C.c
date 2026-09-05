#include <dolphin/types.h>

extern const f32 lbl_8029EE0C;
extern const f32 lbl_8029EE10;
extern const f32 lbl_8029EE58;
extern const f32 lbl_8029EE5C;

/**
 * @note Address: 0x800BDA6C
 * @note Size: 0x3C
 *
 * Init-style setter, same family as fn_800BCBF8 (game/fn_800BCBF8.c):
 * +0x300=0 (s32), +0x340/+0x344/+0x33c=lbl_8029EE58 (3.8f, shared
 * register across all 3 stores), +0x334/+0x338=lbl_8029EE5C
 * (-0.17453294f, shared register), +0x348=lbl_8029EE0C (2.5f, shared
 * with fn_800BCBF8), +0x34c=lbl_8029EE10 (0.5f, shared with
 * fn_800BCBF8), +0x2f1=0 (s8). Real struct/field names unconfirmed; no
 * caller found yet.
 *
 * TRUE 100% - found via m2c_sweep automated scan; the only fix needed
 * was referencing the real named float constants instead of m2c's bare
 * literals.
 */
void fn_800BDA6C(void *arg0) {
    u8 *base = (u8 *) arg0;

    *(s32 *) (base + 0x300) = 0;
    *(f32 *) (base + 0x340) = lbl_8029EE58;
    *(f32 *) (base + 0x344) = lbl_8029EE58;
    *(f32 *) (base + 0x33c) = lbl_8029EE58;
    *(f32 *) (base + 0x334) = lbl_8029EE5C;
    *(f32 *) (base + 0x338) = lbl_8029EE5C;
    *(f32 *) (base + 0x348) = lbl_8029EE0C;
    *(f32 *) (base + 0x34c) = lbl_8029EE10;
    *(s8 *) (base + 0x2f1) = 0;
}
