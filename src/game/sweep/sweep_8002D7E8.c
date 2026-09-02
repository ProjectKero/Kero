/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include "m2c_macros.h"

extern s32 MaybeClassifySlotHeight(void *ctx);

/**
 * Part of a batch-mined cluster sharing one exact shape: call a 1-arg
 * getter with `list-4`, store its return value into `dest+0x10` - same
 * "dest+0x10" result-buffer convention as game/GetActorExtraDataField.c.
 * Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table), no direct bl callers.
 */
void MaybeForwardValueToDestField0x10_5(void *dest, void *list) {
    *(s32 *) ((u8 *) dest + 0x10) = MaybeClassifySlotHeight(*(void **) ((u8 *) list - 4));
}

extern s32 fn_8007860C(s32 arg);

/**
 * Part of a batch-mined cluster sharing one exact shape: call a 1-arg
 * getter with `list-4`, store its return value into `dest+0x10` - same
 * "dest+0x10" result-buffer convention as game/GetActorExtraDataField.c.
 * Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table), no direct bl callers.
 */
void MaybeForwardValueToDestField0x10_4(void *dest, void *list) {
    *(s32 *) ((u8 *) dest + 0x10) = fn_8007860C(*(s32 *) ((u8 *) list - 4));
}

