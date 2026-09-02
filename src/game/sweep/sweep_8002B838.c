/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_800529E4(s32 a, s32 b, void *c, s32 d, s32 e, s32 f);

void MaybeForwardSpawnParams3(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_800529E4(list[-5], list[-4], 0, list[-3], list[-2], list[-1]);
}

extern s32 fn_8004A3CC(s32 a, s32 b, s32 c, void *d, f32 e);

void MaybeForwardSpawnParams2(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_8004A3CC(list[-4], list[-3], list[-2], (void *) list, *(f32 *) &list[-1]);
}
