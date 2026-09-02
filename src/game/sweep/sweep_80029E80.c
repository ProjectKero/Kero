/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_80134C74(s32 a, s32 b, s32 c, s32 d);

void MaybeForwardThreeValuesWithSelf(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80134C74((s32) dest->ownerPtr, list[-3], list[-2], list[-1]);
}
