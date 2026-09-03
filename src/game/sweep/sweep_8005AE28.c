/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/game.h"

s32 fn_8005AE28(void *arg0) {
    MaybeSetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, M2C_FIELD(M2C_FIELD(arg0, void **, 0x74), u8 *, 0x21));
    return 1;
}

