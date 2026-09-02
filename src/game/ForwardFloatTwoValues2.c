#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_8005ADF4(f32 a, s32 b, s32 c);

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
