/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern u8 *lbl_8029C0A8;

void MaybeForwardMessageChannelIsNine(ActorEventRecord *dest) {
    dest->result = (*lbl_8029C0A8 == 9);
}
