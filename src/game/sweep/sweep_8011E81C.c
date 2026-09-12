/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
/* INVESTIGATED, not graduated (2026-09 sweep-depth pass): forwards to
 * ARGetBaseAddress (now landed in dolphin/ar/ar.c - was fn_800E0170, a
 * real Dolphin SDK function, not a mystery constant getter). Not
 * graduated since this thunk's own real caller is still unconfirmed. */
#include <dolphin/types.h>
#include "m2c_macros.h"

extern u32 ARGetBaseAddress(void);

void Thunk_8011E81C(void) {
    ARGetBaseAddress();
}

