/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/Message.h"

void fn_800CEBF4(s32 *arg0, s32 arg1) {
    *arg0 = (s32) MaybeSetMessageBuffer(arg1);
}

void Thunk_800CEC28(void) {
    M2C_UNK fn_80128134();                              /* extern */

    fn_80128134();

}

