#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_8005126C(s32 a, f32 b, f32 c, f32 d);

/**
 * @note Address: 0x8002B698
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Forwards 4 argSlots
 * values (1 int/pointer, 3 float) to a 4-arg target, no result stored.
 * Target not independently landed.
 */
void MaybeForwardIntThreeFloats1(ActorEventRecord *dest, s32 *list) {
    fn_8005126C(list[-4], *(f32 *) &list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}
