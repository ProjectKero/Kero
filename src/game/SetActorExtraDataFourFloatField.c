#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/* Both functions batch-mined from g_actorInitValueHandlers. `dest`
 * (K&R dead first param) is never touched. Both target `list[-5]`'s
 * own `+0x74` extra-data buffer (same buffer game/AllocExtraBuffer.c
 * manages, no NULL check here) and write 4 consecutive f32 fields
 * from `list[-4]/list[-3]/list[-2]/list[-1]`; they differ only in the
 * target offset. Both TRUE 100%, confirmed via raw_bytes_match. */

/**
 * @note Address: 0x800290E0
 * @note Size: 0x2C
 *
 * Writes to `+0x20/+0x24/+0x28/+0x2C`.
 */
void OpSetActorExtraDataFourFloatField0x20(ActorEventRecord *dest, s32 *list) {
    void *extraData = *(void **) ((u8 *) ARG(s32, 5) + 0x74);

    *(f32 *) ((u8 *) extraData + 0x20) = list[-4];
    *(f32 *) ((u8 *) extraData + 0x24) = list[-3];
    *(f32 *) ((u8 *) extraData + 0x28) = list[-2];
    *(f32 *) ((u8 *) extraData + 0x2C) = list[-1];
}

/**
 * @note Address: 0x8002910C
 * @note Size: 0x2C
 *
 * Sibling of OpSetActorExtraDataFourFloatField0x20 (same shape):
 * writes to `+0x10/+0x14/+0x18/+0x1C`.
 */
void OpSetActorExtraDataFourFloatField0x10(ActorEventRecord *dest, s32 *list) {
    void *extraData = *(void **) ((u8 *) ARG(s32, 5) + 0x74);

    *(f32 *) ((u8 *) extraData + 0x10) = list[-4];
    *(f32 *) ((u8 *) extraData + 0x14) = list[-3];
    *(f32 *) ((u8 *) extraData + 0x18) = list[-2];
    *(f32 *) ((u8 *) extraData + 0x1C) = list[-1];
}
