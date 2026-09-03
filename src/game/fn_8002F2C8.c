#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void MaybeSetActorExtraDataAngle0x14FromDegrees(void *actor, f32 degrees);

/**
 * @note Address: 0x8002F2C8
 * @note Size: 0x28
 *
 * Forwards list[-2] and list[-1]-as-float to
 * game/SetActorExtraDataAngle0x14FromDegrees.c's
 * MaybeSetActorExtraDataAngle0x14FromDegrees, now landed. No result
 * stored.
 */
void fn_8002F2C8(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    MaybeSetActorExtraDataAngle0x14FromDegrees((void *) args[-2], *(f32 *) &args[-1]);
}
