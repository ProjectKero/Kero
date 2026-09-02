/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *MaybeConfigureRenderSlot(void *ctx, s32 value);

void MaybeForwardConfigureRenderSlot(ActorEventRecord *dest, s32 *list) {
    dest->result = (s32) MaybeConfigureRenderSlot((void *) list[-2], list[-1]);
}
