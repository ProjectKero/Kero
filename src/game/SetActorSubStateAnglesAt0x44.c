#include <dolphin/types.h>

extern const f32 kDegToRad2;

/**
 * @note Address: 0x80041B08
 * @note Size: 0x20
 *
 * TRUE 100% - named the pooled float constant (kDegToRad2, pi/180 - a
 * second .sdata2 occurrence of the deg-to-rad constant, shared with
 * MaybeSetProjectileVelocity below, same address) instead of a bare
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

/**
 * @note Address: 0x80041B28
 * @note Size: 0x1C
 *
 * Real logic confirmed via ground-truth disasm; hypothesis (not
 * independently confirmed): a projectile-launch velocity setter.
 * kDegToRad2 (0.017453292f = pi/180, a second .sdata2 occurrence of the
 * deg-to-rad constant, shared with SetActorSubStateAnglesAt0x44 above)
 * sits immediately after CalcProjectileRange.c's own `kGravity` (9.81,
 * confirmed) in the same .sdata2 constants pool, and this function
 * scales one of its two float args by it (negated) while passing the
 * other through unscaled - the same horizontal/vertical split
 * CalcProjectileRange's own launch-angle formula implies. Sets actor's
 * extra-data buffer (+0x74)'s own +0x3C field to `horizontalSpeed` and
 * +0x40 to `-verticalSpeed * kDegToRad2`.
 */
void MaybeSetProjectileVelocity(void *actor, f32 horizontalSpeed, f32 verticalSpeed) {
    f32 scaledVerticalSpeed = kDegToRad2 * -verticalSpeed;
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    *(f32 *) ((u8 *) extraData + 0x3C) = horizontalSpeed;
    *(f32 *) ((u8 *) extraData + 0x40) = scaledVerticalSpeed;
}
