/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
/* INVESTIGATED, not graduated (2026-09 sweep-depth pass): forwards to
 * fn_800E0170 (game/sweep/sweep_800E0170.c, a constant-0x4000 getter,
 * still not independently named). Not graduated since neither this
 * thunk's own real caller nor the callee's real semantic role are
 * confirmed - see sweep_800E0170.c's own comment for the full writeup. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void Thunk_8011E81C(void) {
    M2C_UNK fn_800E0170();                              /* extern */

    fn_800E0170();

}

