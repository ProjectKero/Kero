/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

M2C_UNK fn_800F747C(s32, s32, s32 *, s32);          /* extern */

s32 fn_80101194(M2C_UNK);                           /* extern */

s32 fn_80101204(s32, s32);                          /* extern */

extern s32 lbl_8029C538;



s32 fn_800FC360(s32 arg0, s32 arg1, s32 *arg2, s32 arg3) {

    s32 var_r3;



    var_r3 = 0;

    if ((s32) lbl_8029C538 == 0) {

        var_r3 = fn_80101194(0xE100);

        if (var_r3 == 0) {

            lbl_8029C538 = 1;

        }

    }

    if (var_r3 != 0) {

        return 1;

    }

    if (fn_80101204(arg1, *arg2) != 0) {

        *arg2 = 0;

        return 1;

    }

    fn_800F747C(arg0, arg1, arg2, arg3);

    return 0;

}

