/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeForwardSpawnParamsWithChannels(s32 *arg0, void *arg1) {
    s32 fn_800438AC(s32, s32, s32, u16, u16, u16);      /* static */

    arg0[4] = fn_800438AC(M2C_FIELD(arg1, s32 *, -0x18), M2C_FIELD(arg1, s32 *, -0x14), M2C_FIELD(arg1, s32 *, -0x10), M2C_FIELD(M2C_FIELD(arg1, void **, -0xC), u16 *, 0x14), M2C_FIELD(M2C_FIELD(arg1, void **, -8), u16 *, 0x14), M2C_FIELD(M2C_FIELD(arg1, void **, -4), u16 *, 0x14));

}

