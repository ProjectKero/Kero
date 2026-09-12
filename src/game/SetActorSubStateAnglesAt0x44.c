#include <dolphin/types.h>

extern const f32 kDegToRad2;

/**
 * @note Address: 0x80041B08
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Sets actor's extra-data buffer (+0x74)'s own +0x44/+0x48/+0x4C
 * fields to `pitchDeg*kDegToRad2`, `value`, and `yawDeg*kDegToRad2`
 * respectively.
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
 * @note Match: 100%
 *
 * Sets actor's extra-data buffer (+0x74)'s own +0x3C field to
 * `horizontalSpeed` and +0x40 to `-verticalSpeed * kDegToRad2`.
 */
void MaybeSetProjectileVelocity(void *actor, f32 horizontalSpeed, f32 verticalSpeed) {
    f32 scaledVerticalSpeed = kDegToRad2 * -verticalSpeed;
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    *(f32 *) ((u8 *) extraData + 0x3C) = horizontalSpeed;
    *(f32 *) ((u8 *) extraData + 0x40) = scaledVerticalSpeed;
}
