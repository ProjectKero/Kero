#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80028CFC
 * @note Size: 0x2C
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. `list[-4]` is an "actor" pointer; its own
 * `+0x74` extra-data buffer (same buffer game/AllocExtraBuffer.c
 * manages and game/GetActorExtraDataField.c reads, no NULL check here)
 * gets `-list[-3]` and `-list[-2]` (negated f32) written to
 * `+0x10`/`+0x14`, then `list[-1]` unmodified (plain s32, not negated)
 * to `+0x18`. The negation on only the first 2 of 3 consecutive fields
 * is a genuine asymmetry in retail's own code, not a transcription
 * choice here. TRUE 100%, confirmed via raw_bytes_match.
 */
void MaybeSetActorExtraDataNegatedXYAndWord0x10(ActorEventRecord *dest, s32 *list) {
    void *extraData = *(void **) ((u8 *) list[-4] + 0x74);

    *(f32 *) ((u8 *) extraData + 0x10) = -(*(f32 *) &list[-3]);
    *(f32 *) ((u8 *) extraData + 0x14) = -(*(f32 *) &list[-2]);
    *(s32 *) ((u8 *) extraData + 0x18) = list[-1];
}
