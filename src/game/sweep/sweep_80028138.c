/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeForwardFloatDiv(f32 *arg0, f32 *arg1) {

    arg0[4] = (f32) (arg1[-2] / arg1[-1]);

}

void MaybeForwardFloatMul(f32 *arg0, f32 *arg1) {

    arg0[4] = (f32) (arg1[-2] * arg1[-1]);

}

void MaybeForwardIntDiv(s32 *arg0, s32 *arg1) {

    arg0[4] = (s32) ((s32) arg1[-2] / (s32) arg1[-1]);

}

void MaybeForwardIntMul(s32 *arg0, s32 *arg1) {

    arg0[4] = (s32) (arg1[-2] * arg1[-1]);

}

void MaybeForwardFloatSub(f32 *arg0, f32 *arg1) {

    arg0[4] = (f32) (arg1[-2] - arg1[-1]);

}

void MaybeForwardFloatAdd(f32 *arg0, f32 *arg1) {

    arg0[4] = (f32) (arg1[-2] + arg1[-1]);

}

void MaybeForwardIntSub(s32 *arg0, s32 *arg1) {

    arg0[4] = (s32) (arg1[-2] - arg1[-1]);

}

void MaybeForwardIntAdd(s32 *arg0, s32 *arg1) {

    arg0[4] = (s32) (arg1[-2] + arg1[-1]);

}

