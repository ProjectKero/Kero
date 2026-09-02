/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 ResolveRelOffsetEntry(s32 base, s32 relOffset);
extern s32 fn_80036EC0(s32 a, s32 b, s32 c);

void MaybeForwardResolvedOffsetCall2(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80036EC0(list[-3], ResolveRelOffsetEntry((s32) dest->ownerPtr, list[-2]) + 4, list[-1]);
}

extern s32 fn_80037138(s32 arg);

/**
 * Part of a batch-mined cluster sharing one exact shape: call a 1-arg
 * getter with `list-4`, store its return value into `dest+0x10` - same
 * "dest+0x10" result-buffer convention as game/GetActorExtraDataField.c.
 * Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table), no direct bl callers.
 */
void MaybeForwardValueToDestField0x10_18(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_80037138(list[-1]);
}

