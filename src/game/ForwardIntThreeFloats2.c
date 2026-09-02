#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_80041B08(s32 a, f32 b, f32 c, f32 d);

/**
 * @note Address: 0x8002BB6C
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Byte-for-byte identical
 * shape to game/ForwardIntThreeFloats1.c, forwarding to fn_80041B08
 * instead. Target not independently landed.
 */
void MaybeForwardIntThreeFloats2(ActorEventRecord *dest, s32 *list) {
    fn_80041B08(list[-4], *(f32 *) &list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}
