#include <dolphin/types.h>

extern const f32 kDegToRadAngle0x58;

/**
 * @note Address: 0x80037164
 * @note Size: 0x20
 *
 * TRUE 100% - named the pooled float constant (kDegToRadAngle0x58, pi/180)
 * instead of a bare 0.017453292f literal, closing the old anonymous-vs-
 * named relocation gap. Byte-identical shape to
 * game/SetActorSubStateAnglesAt0x6C.c, offset group +0x58/+0x5C/+0x60
 * instead. Called from game/ActorEventHandlerCluster_8002BE8C.c's
 * MaybeForwardIntThreeFloats4.
 */
void SetActorSubStateAnglesAt0x58(void *ctx, f32 pitchDeg, f32 value, f32 yawDeg) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    *(f32 *) ((u8 *) sub + 0x58) = kDegToRadAngle0x58 * pitchDeg;
    *(f32 *) ((u8 *) sub + 0x5C) = value;
    *(f32 *) ((u8 *) sub + 0x60) = kDegToRadAngle0x58 * yawDeg;
}
