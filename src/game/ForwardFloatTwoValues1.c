#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_80060EC8(f32 a, s32 b, s32 c);

/**
 * @note Address: 0x8002DFDC
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (1 float, 2 int/pointer) to a 3-arg target, no result stored.
 * Target not independently landed.
 */
void MaybeForwardFloatTwoValues1(ActorEventRecord *dest, s32 *list) {
    fn_80060EC8(*(f32 *) &list[-3], list[-2], list[-1]);
}
