/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeForwardLevelDataParams3(s32 *arg0, s32 *arg1) {
    s32 fn_8009888C(s32, s32, s32);                     /* static */
    
    extern s32 g_levelData;

    arg0[4] = fn_8009888C(g_levelData, arg1[-2], arg1[-1]);

}

void MaybeForwardLevelDataParams2(s32 *arg0) {
    s32 fn_800988C4(s32);                               /* static */
    
    extern s32 g_levelData;

    arg0[4] = fn_800988C4(g_levelData);

}

void MaybeForwardLevelDataParams1(s32 *arg0, void *arg1) {
    s32 ResolveRelOffsetEntry(s32, s32);                          /* extern */
    
    s32 fn_800988F8(s32, s32, s32, f32, f32);           /* static */
    
    extern s32 g_levelData;
    
    extern f32 lbl_8029CFAC;
    
    extern f32 lbl_8029CFB0;

    arg0[4] = fn_800988F8(g_levelData, ResolveRelOffsetEntry(arg0[10], M2C_FIELD(arg1, s32 *, -0x10)), M2C_FIELD(arg1, s32 *, -0xC), (lbl_8029CFAC * M2C_FIELD(arg1, f32 *, -8)) / lbl_8029CFB0, M2C_FIELD(arg1, f32 *, -4));

}

