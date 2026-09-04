#include <dolphin/types.h>

extern const f32 kDegToRad2;

/**
 * @note Address: 0x80041B08
 * @note Size: 0x20
 *
 * TRUE 100% - named the pooled float constant (kDegToRad2, pi/180 - a
 * second .sdata2 occurrence of the deg-to-rad constant, shared with
 * game/SetProjectileVelocity.c, same address) instead of a bare
 * 0.017453292f literal, closing the old anonymous-vs-named relocation
 * gap. Byte-identical shape to game/SetActorSubStateAnglesAt0x6C.c,
 * offset group +0x44/+0x48/+0x4C instead. Called from
 * game/ActorEventHandlerCluster_8002B998.c's MaybeForwardIntThreeFloats2.
 */
void SetActorSubStateAnglesAt0x44(void *ctx, f32 pitchDeg, f32 value, f32 yawDeg) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    *(f32 *) ((u8 *) sub + 0x44) = kDegToRad2 * pitchDeg;
    *(f32 *) ((u8 *) sub + 0x48) = value;
    *(f32 *) ((u8 *) sub + 0x4C) = kDegToRad2 * yawDeg;
}
