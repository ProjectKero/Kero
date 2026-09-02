/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void Thunk_8002AD0C(s32 *arg0, s32 *arg1) {
    s32 ResolveRelOffsetEntry(s32, s32);                          /* extern */
    
    M2C_UNK Nop_80069BDC(s32, s32, s32);                 /* static */
    
    extern s32 g_levelData;

    Nop_80069BDC(g_levelData + 0x808, ResolveRelOffsetEntry(arg0[10], arg1[-1]) + 4, g_levelData);

}

