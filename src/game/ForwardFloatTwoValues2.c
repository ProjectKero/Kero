#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_8005ADF4(f32 a, s32 b, s32 c);
extern void fn_8005AC10(s32 a, s32 b, s32 c, f32 d);

/**
 * @note Address: 0x8002E3A0
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Byte-for-byte identical
 * shape to game/ForwardFloatTwoValues1.c, forwarding to fn_8005ADF4
 * instead. Target not independently landed.
 */
void MaybeForwardFloatTwoValues2(ActorEventRecord *dest, s32 *list) {
    fn_8005ADF4(*(f32 *) &list[-3], list[-2], list[-1]);
}

/**
 * @note Address: 0x8002E3CC
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm. Forwards 4 argSlots
 * values (3 int/pointer, 1 trailing float) to a 4-arg target, no
 * result stored. Target not independently landed.
 */
void MaybeForwardThreeValuesOneFloat1(ActorEventRecord *dest, s32 *list) {
    fn_8005AC10(list[-4], list[-3], list[-2], *(f32 *) &list[-1]);
}
