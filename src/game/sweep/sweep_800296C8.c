/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

void MaybeForwardSwapActorField0x17(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-2];

    if (actor != NULL) {
        dest->result = *((u8 *) actor + 0x17);
        *((u8 *) actor + 0x17) = (u8) list[-1];
    }
}
