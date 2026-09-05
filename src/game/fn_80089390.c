#include <dolphin/types.h>

extern const f32 kPresetField3COne;
extern const f32 kPresetField40Zero;

/**
 * @note Address: 0x80089390
 * @note Size: 0x30
 *
 * Preset-init, same shape as game/fn_80088680.c's own comment describes:
 * id=0xd (+0xc), +0x34=0x12c, +0x48=kPresetField40Zero (reusing the same
 * shared zero constant as +0x40, instead of a distinct kPresetField48Value*
 * constant like the other members of this family).
 *
 * TRUE 100% - same reversed-declaration-order fix as game/fn_80088680.c -
 * see that file's own comment for the full writeup.
 */
void fn_80089390(void *a) {
    u8 *base = (u8 *) a;
    f32 t2, t1, t0;

    *(u16 *) (base + 0xa) = 0;
    t0 = kPresetField40Zero;
    *(u16 *) (base + 0xc) = 0xd;
    t1 = kPresetField3COne;
    *(s32 *) (base + 0x34) = 0x12c;
    t2 = kPresetField40Zero;
    *(f32 *) (base + 0x48) = t0;
    *(f32 *) (base + 0x3c) = t1;
    *(f32 *) (base + 0x40) = t2;
}
