/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeForwardActorField0x17(s32 *arg0, void *arg1) {

    arg0[4] = (s32) M2C_FIELD(M2C_FIELD(arg1, void **, -4), u8 *, 0x17);

}

void MaybeForwardActorField0x16(s32 *arg0, void *arg1) {

    arg0[4] = (s32) M2C_FIELD(M2C_FIELD(arg1, void **, -4), u8 *, 0x16);

}

