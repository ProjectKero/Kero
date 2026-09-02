/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

void MaybeForwardClearActorFlag0xC0Field0x16(ActorEventRecord *dest) {
    if (dest->flags2 & 0xC0) {
        dest->flags2 &= ~0xC0;
        *(s32 *) ((u8 *) dest->ownerPtr + 0x4D4) = 0;
    }
}

void MaybeForwardSetActorFlag0x40Field0x16(ActorEventRecord *dest) {
    dest->flags2 |= 0x40;
    *(s32 *) ((u8 *) dest->ownerPtr + 0x4D4) = 1;
}
