/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

/* real name/signature confirmed via pikmin2's DVDSetAutoInvalidation
 * (int DVDSetAutoInvalidation(int newValue)) - autoInvalidation was renamed
 * scope:global in symbols.txt (was scope:local/_ADDRESS-suffixed) when
 * dvd_1.c/dvd_2.c's issueCommand needed to reference it too. */
s32 DVDSetAutoInvalidation(s32 newValue) {
    extern s32 autoInvalidation;

    s32 old = autoInvalidation;

    autoInvalidation = newValue;

    return old;
}

