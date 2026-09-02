#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void MaybeSetProjectileVelocity(void *actor, f32 horizontalSpeed, f32 verticalSpeed);

/**
 * @note Address: 0x8002BB9C
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Forwards 3 argSlots
 * values (1 pointer, 2 float) directly to the already-named
 * MaybeSetProjectileVelocity (game/SetProjectileVelocity.c), no result
 * stored.
 */
void MaybeForwardIntTwoFloats2(ActorEventRecord *dest, s32 *list) {
    MaybeSetProjectileVelocity((void *) list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}
