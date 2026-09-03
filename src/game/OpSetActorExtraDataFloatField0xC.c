#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern f32 lbl_8029CF98;

/**
 * @note Address: 0x80028F94
 * @note Size: 0x28
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. Writes `list[-1]` into `list[-2]`'s own
 * `+0x74` extra-data buffer (same buffer game/AllocExtraBuffer.c
 * manages) at `+0xC`, resets its `+8` field to 0.0f, and clears bit
 * 0x2000 of its `+6` u16 flags word.
 */
void MaybeSetActorExtraDataFloatField0xC(ActorEventRecord *dest, s32 *list) {
    f32 value = *(f32 *) &list[-1];
    void *extraData = *(void **) ((u8 *) list[-2] + 0x74);

    *(f32 *) ((u8 *) extraData + 0xC) = value;
    *(f32 *) ((u8 *) extraData + 8) = lbl_8029CF98;
    *(u16 *) ((u8 *) extraData + 6) &= ~0x2000;
}
