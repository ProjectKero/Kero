/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern f32 fn_8007D2F4(s32 a);

void MaybeForwardFloatResult1(ActorEventRecord *dest, s32 *list) {
    dest->result = (s32) fn_8007D2F4(list[-1]);
}
