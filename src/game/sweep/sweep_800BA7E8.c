#include <dolphin/types.h>

/* Auto-integrated by tools/m2c_sweep.py: byte-exact match confirmed by
 * objdiff against the retail DOL. Real name/struct layout unconfirmed -
 * treat "fn_"/arg0 as placeholders, not verified beyond the offsets this
 * function itself touches. */
void fn_800BA7E8(void *arg0, u32 arg1, s32 arg2) {
    *(s32 *) ((u8 *) arg0 + 0x28) = arg2;
    if (*(u32 *) ((u8 *) arg0 + 0x30) != 0) {
        *(u32 *) ((u8 *) arg0 + 0x34) = arg1;
        *(s16 *) ((u8 *) arg0 + 0x2E) = 0;
    } else {
        *(u32 *) ((u8 *) arg0 + 0x30) = arg1;
        *(s16 *) ((u8 *) arg0 + 0x2C) = 0;
    }
}
