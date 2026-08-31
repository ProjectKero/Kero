/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void Thunk_800CBD38(void) {
    M2C_UNK fn_800CD028();                              /* static */

    fn_800CD028();

}

void fn_800CBD58(void *arg0) {
    M2C_UNK fn_800CD068(s32, s32, s32, s32, f32);       /* static */

    s32 temp_r4;



    temp_r4 = M2C_FIELD(arg0, s32 *, 0xC);

    fn_800CD068(temp_r4, temp_r4, temp_r4 + 0x24, temp_r4 + 0x18, M2C_FIELD(arg0, f32 *, 4));

}

void Thunk_800CBD8C(s32 *arg0) {
    M2C_UNK Thunk_800CD5B4(s32);                           /* static */

    Thunk_800CD5B4(arg0[29] + 4);

}

void Thunk_800CBDB4(void) {
    M2C_UNK Thunk_800CD3A8();                              /* static */

    Thunk_800CD3A8();

}

