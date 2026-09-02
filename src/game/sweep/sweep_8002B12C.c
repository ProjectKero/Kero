/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_800CC04C(s32 a, s32 b, void *c, f32 d, f32 e, f32 f, f32 g);

void MaybeForwardSoundParams2(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_800CC04C(list[-6], list[-5], (void *) list, *(f32 *) &list[-4], *(f32 *) &list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}
