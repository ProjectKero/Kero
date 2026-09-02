/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

void MaybeForwardSetActorFlagsAndField0x18(ActorEventRecord *dest, s32 *list) {
    dest->flags1 |= 0x40;
    dest->field0x18 = list[-1];
}

void MaybeForwardEndingStateByte(ActorEventRecord *dest) {
    extern s32 MaybeGetEndingStateByte(void);
    dest->result = MaybeGetEndingStateByte();
}
