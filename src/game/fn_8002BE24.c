#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void MaybeSetActorExtraDataFloatField0x78(void *actor, f32 value);

/**
 * @note Address: 0x8002BE24
 * @note Size: 0x28
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Forwards list[-2] (actor pointer) and list[-1] (float) to
 * MaybeSetActorExtraDataFloatField0x78 (game/SetActorExtraDataFloatField0x78.c) -
 * this is that function's previously-unidentified caller.
 */
void fn_8002BE24(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    MaybeSetActorExtraDataFloatField0x78((void *) args[-2], *(f32 *) &args[-1]);
}
