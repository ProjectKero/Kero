#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_80032148(s32 a, f32 b, f32 c);

/**
 * @note Address: 0x80028D84
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Byte-for-byte identical
 * shape to game/ForwardIntTwoFloats1.c/2.c/3.c, forwarding to
 * fn_80032148 instead. Target not independently landed.
 */
void MaybeForwardIntTwoFloats4(ActorEventRecord *dest, s32 *list) {
    fn_80032148(list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}
