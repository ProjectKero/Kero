#include <dolphin/types.h>

extern void MaybeIncrementActorCounterByte0x1E(void *actor);

/**
 * @note Address: 0x8002BAF0
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeIncrementActorCounterByte0x1E (game/ActorCounterByte0x1E.c,
 * formerly fn_80043898) instead. Same per-actor-type dispatch table
 * (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue20(s32 unused, void *ctx) {
    MaybeIncrementActorCounterByte0x1E(*(void **) ((u8 *) ctx - 4));
}
