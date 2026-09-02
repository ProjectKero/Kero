/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *AllocActor(s32 type, s32 initData, s32 param2);

void MaybeForwardAllocActor(ActorEventRecord *dest, s32 *list) {
    dest->result = (s32) AllocActor(list[-3], list[-2], list[-1]);
}
