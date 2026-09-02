/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeForwardSpawnActorFromPool(s32 *arg0, s32 *arg1) {
    s32 fn_800A62EC(s32, s32, void *);                  /* static */
    
    extern void *lbl_8029C074;

    arg0[4] = fn_800A62EC(M2C_FIELD(lbl_8029C074, s32 *, 0x58), arg1[-1], lbl_8029C074);

}

