/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_8004C2B4(s32 a, s32 b, s32 c, void *d, f32 e, f32 f);

void MaybeForwardSpawnParams1(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_8004C2B4(list[-5], list[-4], list[-3], (void *) list, *(f32 *) &list[-2], *(f32 *) &list[-1]);
}

void Nop_8002B98C(void) {
}

void Nop_8002B990(void) {
}

void Nop_8002B994(void) {
}
