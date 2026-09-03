#include <dolphin/types.h>

extern f32 kDegToRad2;

/**
 * @note Address: 0x80041B28
 * @note Size: 0x1C
 *
 * Real logic confirmed via ground-truth disasm; hypothesis (not
 * independently confirmed): a projectile-launch velocity setter.
 * kDegToRad2 (0.017453292f = pi/180, a second .sdata2 occurrence of the
 * deg-to-rad constant, shared with game/SetActorSubStateAnglesAt0x44.c,
 * same address) sits immediately after CalcProjectileRange.c's own
 * `kGravity` (9.81, confirmed) in the same .sdata2 constants pool, and
 * this function scales one of its two float args by it (negated)
 * while passing the other through unscaled - the same
 * horizontal/vertical split CalcProjectileRange's own launch-angle
 * formula implies. Sets actor's extra-data buffer (+0x74)'s own +0x3C
 * field to `horizontalSpeed` and +0x40 to `-verticalSpeed * kDegToRad2`.
 */
void MaybeSetProjectileVelocity(void *actor, f32 horizontalSpeed, f32 verticalSpeed) {
    f32 scaledVerticalSpeed = kDegToRad2 * -verticalSpeed;
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    *(f32 *) ((u8 *) extraData + 0x3C) = horizontalSpeed;
    *(f32 *) ((u8 *) extraData + 0x40) = scaledVerticalSpeed;
}
