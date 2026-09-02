/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

void MaybeForwardResolvedOffsetCall2(s32 *arg0, s32 *arg1) {
    s32 ResolveRelOffsetEntry(s32, s32);                          /* extern */
    
    s32 fn_80036EC0(s32, s32, s32);                     /* static */

    arg0[4] = fn_80036EC0(arg1[-3], ResolveRelOffsetEntry(arg0[10], arg1[-2]) + 4, arg1[-1]);

}

extern s32 fn_80037138(s32 arg);

/**
 * Part of a batch-mined cluster sharing one exact shape: call a 1-arg
 * getter with `list-4`, store its return value into `dest+0x10` - same
 * "dest+0x10" result-buffer convention as game/GetActorExtraDataField.c.
 * Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table), no direct bl callers.
 */
void MaybeForwardValueToDestField0x10_18(void *dest, void *list) {
    *(s32 *) ((u8 *) dest + 0x10) = fn_80037138(*(s32 *) ((u8 *) list - 4));
}

