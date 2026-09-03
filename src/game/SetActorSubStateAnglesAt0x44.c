#include <dolphin/types.h>

/**
 * @note Address: 0x80041B08
 * @note Size: 0x20
 *
 * True 100% except 1 accepted anonymous-vs-named pooled-float-constant
 * relocation gap (0.017453292f = pi/180 - same class as
 * game/Mtx33ToMtx44.c). Byte-identical shape to
 * game/SetActorSubStateAnglesAt0x6C.c, offset group +0x44/+0x48/+0x4C
 * instead. Called from game/ForwardIntThreeFloats2.c's
 * MaybeForwardIntThreeFloats2.
 */
void SetActorSubStateAnglesAt0x44(void *ctx, f32 pitchDeg, f32 value, f32 yawDeg) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    *(f32 *) ((u8 *) sub + 0x44) = 0.017453292f * pitchDeg;
    *(f32 *) ((u8 *) sub + 0x48) = value;
    *(f32 *) ((u8 *) sub + 0x4C) = 0.017453292f * yawDeg;
}
