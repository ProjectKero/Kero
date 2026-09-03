#include <dolphin/types.h>

extern void MaybeIncrementActorCounterByte0x32(void *actor);

/**
 * @note Address: 0x8002C064
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeIncrementActorCounterByte0x32 (game/ActorCounterByte0x32.c,
 * formerly fn_80037AB0) instead. Same per-actor-type dispatch table
 * (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue30(s32 unused, void *ctx) {
    MaybeIncrementActorCounterByte0x32(*(void **) ((u8 *) ctx - 4));
}
