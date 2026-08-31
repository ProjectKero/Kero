/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_8004DB48(void) {
    extern s32 lbl_8029C0B0;
    
    extern s32 lbl_8029C0B4;

    lbl_8029C0B4 = 0;

    lbl_8029C0B0 = 0;

}

u8 fn_8004DB58(void *arg0) {

    void *temp_r3;



    temp_r3 = M2C_FIELD(arg0, void **, 0x74);

    M2C_FIELD(temp_r3, u8 *, 0x1E) = 1U;

    return M2C_FIELD(temp_r3, u8 *, 0x1E);

}

