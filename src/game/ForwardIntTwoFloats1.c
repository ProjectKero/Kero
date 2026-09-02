#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_8005128C(s32 a, f32 b, f32 c);

/**
 * @note Address: 0x8002B71C
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (1 int/pointer, 2 float) to a 3-arg target, no result stored.
 * Same shape as game/ForwardIntTwoFloats2.c's call to
 * MaybeSetProjectileVelocity - likely a sibling function, target not
 * independently landed.
 */
void MaybeForwardIntTwoFloats1(ActorEventRecord *dest, s32 *list) {
    fn_8005128C(list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}
