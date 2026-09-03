#include <dolphin/types.h>

/**
 * @note Address: 0x80037164
 * @note Size: 0x20
 *
 * True 100% except 1 accepted anonymous-vs-named pooled-float-constant
 * relocation gap (0.017453292f = pi/180 - same class as
 * game/Mtx33ToMtx44.c). Byte-identical shape to
 * game/SetActorSubStateAnglesAt0x6C.c, offset group +0x58/+0x5C/+0x60
 * instead. Called from game/ForwardIntThreeFloats4.c's
 * MaybeForwardIntThreeFloats4.
 */
void SetActorSubStateAnglesAt0x58(void *ctx, f32 pitchDeg, f32 value, f32 yawDeg) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    *(f32 *) ((u8 *) sub + 0x58) = 0.017453292f * pitchDeg;
    *(f32 *) ((u8 *) sub + 0x5C) = value;
    *(f32 *) ((u8 *) sub + 0x60) = 0.017453292f * yawDeg;
}
