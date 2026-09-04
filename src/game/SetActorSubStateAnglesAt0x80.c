#include <dolphin/types.h>

extern const f32 kDegToRadAngle0x80;

/**
 * @note Address: 0x80058300
 * @note Size: 0x20
 *
 * TRUE 100% - named the pooled float constant (kDegToRadAngle0x80, pi/180)
 * instead of a bare 0.017453292f literal, closing the old anonymous-vs-
 * named relocation gap. Byte-identical shape to
 * game/SetActorSubStateAnglesAt0x6C.c, offset group +0x80/+0x84/+0x88
 * instead. Called from game/ActorEventHandlerCluster_8002BCB4.c's
 * MaybeForwardIntThreeFloats3.
 */
void SetActorSubStateAnglesAt0x80(void *ctx, f32 pitchDeg, f32 value, f32 yawDeg) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    *(f32 *) ((u8 *) sub + 0x80) = kDegToRadAngle0x80 * pitchDeg;
    *(f32 *) ((u8 *) sub + 0x84) = value;
    *(f32 *) ((u8 *) sub + 0x88) = kDegToRadAngle0x80 * yawDeg;
}
