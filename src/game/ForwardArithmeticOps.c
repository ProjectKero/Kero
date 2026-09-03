#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80028138
 * @note Size: 0xA0 total (8 functions, 0x14/0x14/0x14/0x14/0x14/0x14/0x14/0x14)
 *
 * A cohesive, retail-contiguous cluster of 8 byte-identical-shape
 * two-value arithmetic ops on argSlots, all reached only through
 * g_actorInitValueHandlers: each reads `list[-2]`/`list[-1]` (as f32 or
 * s32 depending on the op), combines them, and stores the result into
 * dest->result (float results reinterpreted via `*(f32 *) &dest->result`,
 * matching the shared-scratch-slot convention documented in
 * game/ActorEventRecord.h). Math/algorithm reduction (plain arithmetic) -
 * no further ambiguity about intent. All 8 confirmed TRUE 100%. Graduated
 * out of the sweep pile as one unit.
 */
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
