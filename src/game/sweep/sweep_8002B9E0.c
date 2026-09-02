/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeForwardThreeValuesResult1(s32 *arg0, s32 *arg1) {
    s32 fn_8004E184(s32, s32, s32);                     /* static */

    arg0[4] = fn_8004E184(arg1[-3], arg1[-2], arg1[-1]);

}

void MaybeForwardResolvedOffsetCall5(s32 *arg0, s32 *arg1) {
    s32 ResolveRelOffsetEntry(s32, s32);                          /* extern */
    
    s32 fn_80042F1C(s32, s32);                          /* static */

    arg0[4] = fn_80042F1C(arg1[-2], ResolveRelOffsetEntry(arg0[10], arg1[-1]) + 4);

}

void MaybeForwardResolvedOffsetCall4(s32 *arg0, s32 *arg1) {
    s32 ResolveRelOffsetEntry(s32, s32);                          /* extern */
    
    s32 fn_80043000(s32, s32, s32);                     /* static */

    arg0[4] = fn_80043000(arg1[-3], arg1[-2], ResolveRelOffsetEntry(arg0[10], arg1[-1]) + 4);

}

