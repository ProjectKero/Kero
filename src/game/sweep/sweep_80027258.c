/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"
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

void MaybeForwardMessageChannelByte(s32 *arg0) {
    extern u8 *lbl_8029C0A8;

    arg0[4] = (s32) *lbl_8029C0A8;

}

void MaybeShiftMessageChannelHistory(void) {
    extern void *lbl_8029C0A8;

    M2C_FIELD(lbl_8029C0A8, u8 *, 1) = (u8) M2C_FIELD(lbl_8029C0A8, u8 *, 0);

    M2C_FIELD(lbl_8029C0A8, u8 *, 0) = 1U;

    M2C_FIELD(lbl_8029C0A8, s8 *, 2) = 0;

}

