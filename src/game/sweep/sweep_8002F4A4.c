/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void Thunk_8002F4A4(s32 arg0) {
    M2C_UNK MaybeReleasePoolNode(s32, s32, void *);              /* extern */

    extern void *lbl_8029C074;

    MaybeReleasePoolNode(M2C_FIELD(lbl_8029C074, s32 *, 0x48), arg0, lbl_8029C074);

}

