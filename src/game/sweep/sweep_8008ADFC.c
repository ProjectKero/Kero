/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/Message.h"

BOOL fn_8008ADFC(u32 *arg0) {
    return ((u32) *arg0 >> 1U) & 1;
}

void fn_8008AE08(f32 *arg0, f32 farg0) {

    arg0[6] = farg0;

}

void fn_8008AE10(f32 *arg0, f32 farg0) {

    arg0[5] = farg0;

}

void fn_8008AE18(s32 *arg0, s32 arg1) {

    arg0[4] = arg1;

}

void fn_8008AE20(s8 *arg0, s8 arg1) {

    arg0[38] = arg1;

}

void fn_8008AE28(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, void **, 0x1C) = MaybeGetMessageBuffer(arg1);

    M2C_FIELD(arg0, u8 *, 0x24) = (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), u16 *, 0);

    M2C_FIELD(arg0, s8 *, 0x25) = (s8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), u16 *, 2);

    M2C_FIELD(arg0, u8 *, 0x26) = (u8) M2C_FIELD(arg0, u8 *, 0x24);

}

