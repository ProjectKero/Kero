#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x800291D0
 * @note Size: 0x24
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. Sibling of
 * game/SetActorExtraDataVec3Field0x18.c (same shape, u16 fields
 * instead of f32): writes `list[-3]/list[-2]/list[-1]` (truncated)
 * into `list[-4]`'s own `+0x74` extra-data buffer at
 * `+0x10/+0x12/+0x14`. TRUE 100%, confirmed via raw_bytes_match.
 */
void MaybeSetActorExtraDataShortTriple0x10(ActorEventRecord *dest, s32 *list) {
    void *extraData = *(void **) ((u8 *) list[-4] + 0x74);

    *(u16 *) ((u8 *) extraData + 0x10) = (u16) list[-3];
    *(u16 *) ((u8 *) extraData + 0x12) = (u16) list[-2];
    *(u16 *) ((u8 *) extraData + 0x14) = (u16) list[-1];
}
