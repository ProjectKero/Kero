/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeForwardClearActorFlag0xC0Field0x16(void *arg0) {

    u16 temp_r4;



    temp_r4 = M2C_FIELD(arg0, u16 *, 0x16);

    if (temp_r4 & 0xC0) {

        M2C_FIELD(arg0, u16 *, 0x16) = (u16) (temp_r4 & 0xFFFFFF3F);

        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s32 *, 0x4D4) = 0;

    }

}

void MaybeForwardSetActorFlag0x40Field0x16(void *arg0) {

    M2C_FIELD(arg0, u16 *, 0x16) = (u16) (M2C_FIELD(arg0, u16 *, 0x16) | 0x40);

    M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s32 *, 0x4D4) = 1;

}

