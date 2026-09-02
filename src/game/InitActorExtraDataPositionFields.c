#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern f32 lbl_8029CF98;

/**
 * @note Address: 0x80029390
 * @note Size: 0x70
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. `list[-5]`'s own `+0x0` pointer ("source")
 * supplies a position: its own `+0x38/+0x3C/+0x40` fields are copied
 * both raw (as s32) and reinterpreted as floats into `list[-5]`'s own
 * `+0x74` extra-data buffer (same buffer game/AllocExtraBuffer.c
 * manages). `list[-3..-1]` (likely a Vec3) go to `+0x20/+0x24/+0x28`,
 * `list[-4]` to `+0xC`, and `+8` is reset to 0.0f. No-op if `source`
 * is NULL.
 */
void MaybeInitActorExtraDataPositionFields(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-5];
    void *source = *(void **) actor;
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    f32 zero = lbl_8029CF98;
    s32 rawX;
    s32 rawY;

    if (source == NULL) {
        return;
    }

    rawX = *(s32 *) ((u8 *) source + 0x38);
    rawY = *(s32 *) ((u8 *) source + 0x3C);
    *(s32 *) ((u8 *) extraData + 0x50) = rawX;
    *(s32 *) ((u8 *) extraData + 0x54) = rawY;
    *(s32 *) ((u8 *) extraData + 0x58) = *(s32 *) ((u8 *) source + 0x40);
    *(f32 *) ((u8 *) extraData + 0x10) = *(f32 *) ((u8 *) source + 0x38);
    *(f32 *) ((u8 *) extraData + 0x14) = *(f32 *) ((u8 *) source + 0x3C);
    *(f32 *) ((u8 *) extraData + 0x18) = *(f32 *) ((u8 *) source + 0x40);
    *(f32 *) ((u8 *) extraData + 0x20) = *(f32 *) &list[-3];
    *(f32 *) ((u8 *) extraData + 0x24) = *(f32 *) &list[-2];
    *(f32 *) ((u8 *) extraData + 0x28) = *(f32 *) &list[-1];
    *(f32 *) ((u8 *) extraData + 0xC) = *(f32 *) &list[-4];
    *(f32 *) ((u8 *) extraData + 8) = zero;
}
