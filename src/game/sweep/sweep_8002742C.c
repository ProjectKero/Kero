/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeSetLevelDataField0x85F8(s32 *arg0, s32 *arg1) {
    s32 ResolveRelOffsetEntry(s32, s32);                          /* extern */
    
    extern void *g_levelData;

    M2C_FIELD(g_levelData, s32 *, 0x85F8) = (s32) (ResolveRelOffsetEntry(arg0[10], arg1[-1]) + 4);

}

