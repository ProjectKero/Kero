/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_8002BF50(s32 *arg0, s32 *arg1) {
    s32 ResolveRelOffsetEntry(s32, s32);                          /* extern */
    
    s32 fn_80036EC0(s32, s32, s32);                     /* static */

    arg0[4] = fn_80036EC0(arg1[-3], ResolveRelOffsetEntry(arg0[10], arg1[-2]) + 4, arg1[-1]);

}

void fn_8002BFA8(s32 *arg0, s32 *arg1) {
    s32 fn_80037138(s32);                               /* static */

    arg0[4] = fn_80037138(arg1[-1]);

}

