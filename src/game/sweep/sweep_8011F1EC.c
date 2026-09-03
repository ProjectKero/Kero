/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_8011F1EC(u8 arg0, void *arg1, void *arg2) {
    M2C_UNK MaybeForwardSimpleEvent3(s32, s32, s32, void *); /* extern */

    switch ((s32) arg0) {                           /* irregular */

    case 0:

        if ((u8) M2C_FIELD(arg2, u8 *, 0x13C) == 0) {

            MaybeForwardSimpleEvent3(M2C_FIELD(arg1, s32 *, 0), M2C_FIELD(arg1, s32 *, 4), M2C_FIELD(arg1, s32 *, 8), arg2);

        }

        /* fallthrough */

    case 1:

        return;

    }

}

