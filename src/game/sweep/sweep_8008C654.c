/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/game.h"

void fn_8008C654(s32 arg0, s32 arg1, s32 arg2) {
    M2C_UNK fn_800AA834(s32, s32, s32);                 /* static */

    MaybeSetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 0);

    MaybeSetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);

    fn_800AA834(arg0, arg1, arg2);

    MaybeSetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);

}

