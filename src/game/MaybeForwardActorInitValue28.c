#include <dolphin/types.h>

extern void MaybeIncrementActorCounterByte0x1D_1(void *actor);

/**
 * @note Address: 0x8002BF2C
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeIncrementActorCounterByte0x1D_1 (game/ActorCounterByte0x1D_1.c,
 * formerly fn_80036EAC) instead. Same per-actor-type dispatch table
 * (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue28(s32 unused, void *ctx) {
    MaybeIncrementActorCounterByte0x1D_1(*(void **) ((u8 *) ctx - 4));
}
