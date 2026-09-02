/* Auto-integrated by tools/m2c_sweep.py: every function below is a
 * byte-exact match confirmed by objdiff against the retail DOL. Names,
 * types, and locals are m2c's raw guesses, not verified - treat every
 * "fn_"/"lbl_" here as an unconfirmed placeholder. */
#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

void MaybeForwardFloatDiv(ActorEventRecord *dest, s32 *list) {
    *(f32 *) &dest->result = *(f32 *) &list[-2] / *(f32 *) &list[-1];
}

void MaybeForwardFloatMul(ActorEventRecord *dest, s32 *list) {
    *(f32 *) &dest->result = *(f32 *) &list[-2] * *(f32 *) &list[-1];
}

void MaybeForwardIntDiv(ActorEventRecord *dest, s32 *list) {
    dest->result = list[-2] / list[-1];
}

void MaybeForwardIntMul(ActorEventRecord *dest, s32 *list) {
    dest->result = list[-2] * list[-1];
}

void MaybeForwardFloatSub(ActorEventRecord *dest, s32 *list) {
    *(f32 *) &dest->result = *(f32 *) &list[-2] - *(f32 *) &list[-1];
}

void MaybeForwardFloatAdd(ActorEventRecord *dest, s32 *list) {
    *(f32 *) &dest->result = *(f32 *) &list[-2] + *(f32 *) &list[-1];
}

void MaybeForwardIntSub(ActorEventRecord *dest, s32 *list) {
    dest->result = list[-2] - list[-1];
}

void MaybeForwardIntAdd(ActorEventRecord *dest, s32 *list) {
    dest->result = list[-2] + list[-1];
}
