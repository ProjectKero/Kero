/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeForwardPrevGameStateIndex(s32 *arg0) {
    extern s16 g_prevGameStateIndex;

    arg0[4] = (s32) g_prevGameStateIndex;

}

void MaybeForwardGameStateIndex(s32 *arg0) {
    extern s16 g_gameStateIndex;

    arg0[4] = (s32) g_gameStateIndex;

}

