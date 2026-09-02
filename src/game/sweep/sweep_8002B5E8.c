/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void Thunk_800CBD38(void);

void Thunk_8002B5E8(void) {
    Thunk_800CBD38();
}

extern s32 fn_8005517C(s32 a, s32 b);

void MaybeForwardTwoValuesResult2(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_8005517C(list[-2], list[-1]);
}
