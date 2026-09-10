#include <dolphin/types.h>

/**
 * @note Address: 0x800BC10C
 * @note Size: 0x3C
 *
 * TRUE 100% match (first-time decompile via tools/m2c_sweep.py). Reads a
 * bitfield at +0x28 of the given struct: if bit 0x2 is set, or arg0 is
 * NULL, returns FALSE outright; otherwise, if bit 0x8000 is set, copies a
 * signed 16-bit value from +0x38 out through arg1 and returns TRUE. Struct/
 * field/caller purpose unconfirmed - sandwiched between game/DrawTextGlyphs.c
 * and game/sweep/sweep_800BC148.c, no obvious relation found in either.
 */
s32 fn_800BC10C(void *arg0, s32 *arg1) {
    u16 flags;

    if (arg0 != NULL) {
        flags = *(u16 *) ((u8 *) arg0 + 0x28);
        if (flags & 2) {
            return 0;
        }
        if (flags & 0x8000) {
            *arg1 = *(s16 *) ((u8 *) arg0 + 0x38);
            return 1;
        }
    }
    return 0;
}
