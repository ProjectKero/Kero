#include <dolphin/types.h>
#include "game/fn_8005128C.h"

extern const f32 kDegToRadAngle0x6C;

/**
 * @note Address: 0x8005128C
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Same 2-field shape as
 * game/SetActorSubStateAnglesAt0x44.c's SetProjectileVelocity
 * (verbatim value, then a second value negated and scaled by the
 * deg-to-rad constant) - the caller's own comment
 * (game/ActorEventHandlerCluster_8002B608.c's OpForwardIntTwoFloats1)
 * already flagged this as "likely a sibling function" before this file
 * existed. Sets actor's extra-data buffer (+0x74)'s own +0x5C field to
 * `horizontalSpeed` and +0x60 to `-verticalSpeed * kDegToRadAngle0x6C`
 * (same pooled constant SetActorSubStateAnglesAt0x6C.c uses, confirmed
 * same .sdata2 address). Real field/parameter meaning beyond the
 * offsets/shape unconfirmed, same caveat as SetProjectileVelocity's
 * own comment.
 */
void fn_8005128C(void *actor, f32 horizontalSpeed, f32 verticalSpeed) {
    f32 scaledVerticalSpeed = kDegToRadAngle0x6C * -verticalSpeed;
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    *(f32 *) ((u8 *) extraData + 0x5C) = horizontalSpeed;
    *(f32 *) ((u8 *) extraData + 0x60) = scaledVerticalSpeed;
}
