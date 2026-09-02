/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

extern void *MaybeConfigureRenderSlot(void *ctx, s32 value);

void MaybeForwardConfigureRenderSlot(s32 *arg0, s32 *arg1) {

    arg0[4] = (s32) MaybeConfigureRenderSlot((void *) arg1[-2], arg1[-1]);

}

