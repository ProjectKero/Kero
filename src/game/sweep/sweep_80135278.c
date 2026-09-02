/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/MTRandom.h"

void MaybeForwardRandomToDestField0x10(ActorEventRecord *dest) {
    dest->result = MTRandomSmall();
}
