#include <dolphin/types.h>

extern const f32 kDegToRadAngle0x6C;

/**
 * @note Address: 0x80051260
 * @note Size: 0xC
 *
 * Stores a f32 into the actor's own extra-data buffer
 * (*(void**)((u8*)actor+0x74)) at +0x68. Same single-field-setter shape
 * as the many confirmed game/SetActorExtraData*Field*.c siblings. No
 * decompiled `bl` caller found yet - real field meaning unconfirmed
 * beyond the offset/width. True 100%. Graduated out of the sweep pile.
 */
void MaybeSetActorExtraDataFloatField0x68(void *actor, f32 value) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    *(f32 *) ((u8 *) extraData + 0x68) = value;
}

/**
 * @note Address: 0x8005126C
 * @note Size: 0x20
 *
 * TRUE 100% - named the pooled float constant (kDegToRadAngle0x6C, pi/180)
 * instead of a bare 0.017453292f literal, closing the old anonymous-vs-
 * named relocation gap. Writes ctx->0x74's own +0x6C/+0x70/+0x74:
 * pitch (degrees->radians), a value stored verbatim, and yaw
 * (degrees->radians). Called from
 * game/ForwardIntThreeFloats1.c's OpForwardIntThreeFloats1, one of 4
 * byte-identical-shape target functions (see game/SetActorSubStateAnglesAt0x58.c,
 * game/SetActorSubStateAnglesAt0x44.c, game/SetActorSubStateAnglesAt0x80.c
 * for the others). Real struct/field names unconfirmed.
 */
void SetActorSubStateAnglesAt0x6C(void *ctx, f32 pitchDeg, f32 value, f32 yawDeg) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);

    *(f32 *) ((u8 *) sub + 0x6C) = kDegToRadAngle0x6C * pitchDeg;
    *(f32 *) ((u8 *) sub + 0x70) = value;
    *(f32 *) ((u8 *) sub + 0x74) = kDegToRadAngle0x6C * yawDeg;
}
