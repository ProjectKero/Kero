/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_80041B44(s32 a, f32 b);

void MaybeForwardSoundParams6(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80041B44(list[-2], *(f32 *) &list[-1]);
}
