/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern u8 lbl_8029C141;

void MaybeForwardCounterByte0x141(ActorEventRecord *dest) {
    dest->result = lbl_8029C141;
}

void MaybeIncrementCounterByte0x141(void) {
    lbl_8029C141 += 1;
}

void MaybeResetCounterByte0x141(void) {
    lbl_8029C141 = 0;
}
