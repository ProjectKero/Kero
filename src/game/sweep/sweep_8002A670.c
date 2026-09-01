/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void fn_8002A670(s32 *arg0) {
    extern s32 StartNewGameSetup(void);

    arg0[4] = StartNewGameSetup();

}

void fn_8002A6A0(s32 *arg0) {
    extern s32 StartNewGameSetup(void);
    extern void SeedNewGameRandomOrder(void);

    SeedNewGameRandomOrder();

    arg0[4] = StartNewGameSetup();

}

