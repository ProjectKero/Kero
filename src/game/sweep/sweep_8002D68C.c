/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include <game/ActorEventRecord.h>

void Thunk_8002D68C(void) {
    M2C_UNK fn_8007D358();                              /* static */

    fn_8007D358();

}

extern s32 fn_8007D5A8(s32 arg);

/**
 * Part of a batch-mined cluster sharing one exact shape: call a 1-arg
 * getter with `list-4`, store its return value into `dest+0x10` - same
 * "dest+0x10" result-buffer convention as game/GetActorExtraDataField.c.
 * Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table), no direct bl callers.
 */
void MaybeForwardValueToDestField0x10_12(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_8007D5A8(list[-1]);
}

void Thunk_8002D6E0(void) {
    M2C_UNK Nop_8007D640();                              /* static */

    Nop_8007D640();

}

