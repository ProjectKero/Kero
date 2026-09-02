/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void Thunk_80026B38(s32 *arg0, s32 *arg1) {
    s32 ResolveRelOffsetEntry(s32, s32);                          /* extern */
    
    M2C_UNK fn_8006F550(s32, s32, s32);                 /* static */

    fn_8006F550(arg1[-3], arg1[-2], ResolveRelOffsetEntry(arg0[10], arg1[-1]));

}

void Thunk_80026B7C(void) {
    M2C_UNK fn_8006F650();                              /* static */

    fn_8006F650();

}

