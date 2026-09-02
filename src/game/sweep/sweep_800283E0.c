/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeForwardAspectRatio(f32 *arg0) {
    extern void *lbl_8029C074;
    
    extern f32 lbl_8029CFAC;
    
    extern f32 lbl_8029CFC0;

    void *temp_r4;



    temp_r4 = M2C_FIELD(lbl_8029C074, void **, 0xC);

    arg0[4] = (f32) ((lbl_8029CFC0 * M2C_FIELD(temp_r4, f32 *, 0x164)) / (lbl_8029CFAC * M2C_FIELD(temp_r4, f32 *, 0x160)));

}

