#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void SetActorSubStateAnglesAt0x80(void *ctx, f32 pitchDeg, f32 value, f32 yawDeg);

/**
 * @note Address: 0x8002BD20
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. Byte-for-byte identical
 * shape to game/ForwardIntThreeFloats1.c, forwarding to
 * game/SetActorSubStateAnglesAt0x80.c instead.
 */
void MaybeForwardIntThreeFloats3(ActorEventRecord *dest, s32 *list) {
    SetActorSubStateAnglesAt0x80((void *) list[-4], *(f32 *) &list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}
