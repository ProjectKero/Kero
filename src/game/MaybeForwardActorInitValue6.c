#include <dolphin/types.h>

extern void MaybeSetActorExtraDataByteFlag0x10(s32 value);

/**
 * @note Address: 0x8002A784
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeSetActorExtraDataByteFlag0x10 (game/
 * NopActorInitTargetCluster_80087868.c) instead. Same per-actor-type
 * dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)),
 * no direct `bl` callers found.
 */
void MaybeForwardActorInitValue6(s32 unused, void *ctx) {
    MaybeSetActorExtraDataByteFlag0x10(*(s32 *) ((u8 *) ctx - 4));
}
