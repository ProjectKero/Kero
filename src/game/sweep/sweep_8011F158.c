/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void Thunk_8011F158(void) {

    OSDisableInterrupts();

}

void Thunk_8011F178(void) {

    OSEnableInterrupts();

}

void Thunk_8011F198(void) {
    extern M2C_UNK (*lbl_8029C6E4)();

    lbl_8029C6E4();

}

