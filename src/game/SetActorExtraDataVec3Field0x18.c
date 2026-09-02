#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80029198
 * @note Size: 0x24
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. Writes 3 consecutive f32 fields
 * (`+0x18/+0x1C/+0x20`, likely a Vec3) into `list[-4]`'s own `+0x74`
 * extra-data buffer (same buffer game/AllocExtraBuffer.c manages, no
 * NULL check here) from `list[-3]/list[-2]/list[-1]`. TRUE 100%,
 * confirmed via raw_bytes_match.
 */
void MaybeSetActorExtraDataVec3Field0x18(ActorEventRecord *dest, s32 *list) {
    void *extraData = *(void **) ((u8 *) list[-4] + 0x74);

    *(f32 *) ((u8 *) extraData + 0x18) = *(f32 *) &list[-3];
    *(f32 *) ((u8 *) extraData + 0x1C) = *(f32 *) &list[-2];
    *(f32 *) ((u8 *) extraData + 0x20) = *(f32 *) &list[-1];
}
