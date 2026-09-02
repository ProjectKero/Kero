/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void Nop_800CBA50(f32 a);
extern s32 fn_800CC190(s32 a, s32 b, f32 c);

void MaybeForwardSoundParams3(ActorEventRecord *dest, s32 *list) {
    s32 result = fn_800CC190(list[-4], list[-3], *(f32 *) &list[-2]);
    Nop_800CBA50(*(f32 *) &list[-1]);
    dest->result = result;
}
