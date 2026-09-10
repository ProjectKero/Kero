/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

s32 __DVDDequeueWaitingQueue(void *arg0) {

    s32 temp_r3;

    void **temp_r4;

    void *temp_r5;



    temp_r3 = OSDisableInterrupts();

    temp_r4 = M2C_FIELD(arg0, void ***, 4);

    temp_r5 = M2C_FIELD(arg0, void **, 0);

    if ((temp_r4 == NULL) || (temp_r5 == NULL)) {

        OSRestoreInterrupts(temp_r3);

        return 0;

    }

    *temp_r4 = temp_r5;

    M2C_FIELD(temp_r5, void ***, 4) = temp_r4;

    OSRestoreInterrupts(temp_r3);

    return 1;

}

