/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_80070E44(s32 arg);

/**
 * Part of a batch-mined cluster sharing one exact shape: call a 1-arg
 * getter with `list-4`, store its return value into `dest+0x10` - same
 * "dest+0x10" result-buffer convention as game/GetActorExtraDataField.c.
 * Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table), no direct bl callers.
 */
void MaybeForwardValueToDestField0x10_10(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80070E44(list[-1]);
}

extern u8 *lbl_8029C0A8;

void MaybeForwardMessageChannelByte(ActorEventRecord *dest) {
    dest->result = *lbl_8029C0A8;
}

void MaybeShiftMessageChannelHistory(void) {
    lbl_8029C0A8[1] = lbl_8029C0A8[0];
    lbl_8029C0A8[0] = 1;
    *(s8 *) (lbl_8029C0A8 + 2) = 0;
}
