/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeForwardSetActorFlagsAndField0x18(void *arg0, s32 *arg1) {

    M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) | 0x40);

    M2C_FIELD(arg0, s32 *, 0x18) = (s32) arg1[-1];

}

void MaybeForwardEndingStateByte(s32 *arg0) {
    extern s32 MaybeGetEndingStateByte(void);

    arg0[4] = MaybeGetEndingStateByte();

}

