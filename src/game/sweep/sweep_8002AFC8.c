/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void Nop_800CBA50(f32 a);
extern s32 fn_800CC04C(s32 a, s32 b, f32 c, f32 d, f32 e, f32 f);

void MaybeForwardSoundParams4(ActorEventRecord *dest, s32 *list) {
    s32 result = fn_800CC04C(list[-7], list[-6], *(f32 *) &list[-5], *(f32 *) &list[-4], *(f32 *) &list[-3], *(f32 *) &list[-2]);
    Nop_800CBA50(*(f32 *) &list[-1]);
    dest->result = result;
}
