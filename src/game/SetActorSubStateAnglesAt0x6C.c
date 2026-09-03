#include <dolphin/types.h>

/**
 * @note Address: 0x8005126C
 * @note Size: 0x20
 *
 * True 100% except 1 accepted anonymous-vs-named pooled-float-constant
 * relocation gap (0.017453292f = pi/180, degree-to-radian - same class
 * as game/Mtx33ToMtx44.c). Writes ctx->0x74's own +0x6C/+0x70/+0x74:
 * pitch (degrees->radians), a value stored verbatim, and yaw
 * (degrees->radians). Called from
 * game/ForwardIntThreeFloats1.c's MaybeForwardIntThreeFloats1, one of 4
 * byte-identical-shape target functions (see game/SetActorSubStateAnglesAt0x58.c,
 * game/SetActorSubStateAnglesAt0x44.c, game/SetActorSubStateAnglesAt0x80.c
 * for the others). Real struct/field names unconfirmed.
 */
void SetActorSubStateAnglesAt0x6C(void *ctx, f32 pitchDeg, f32 value, f32 yawDeg) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    *(f32 *) ((u8 *) sub + 0x6C) = 0.017453292f * pitchDeg;
    *(f32 *) ((u8 *) sub + 0x70) = value;
    *(f32 *) ((u8 *) sub + 0x74) = 0.017453292f * yawDeg;
}
