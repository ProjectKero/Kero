/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/sweep/fn_8011F248.h"

void fn_8011F248(void *arg0) {
    M2C_UNK fn_8011F284(f32, f32, f32, f32, f32);       /* static */

    M2C_FIELD(arg0, s8 *, 0x13C) = 0;

    fn_8011F284(M2C_FIELD(arg0, f32 *, 0x140), M2C_FIELD(arg0, f32 *, 0x148), M2C_FIELD(arg0, f32 *, 0x144), M2C_FIELD(arg0, f32 *, 0x14C), M2C_FIELD(arg0, f32 *, 0x150));

}

