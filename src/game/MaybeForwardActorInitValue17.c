#include <dolphin/types.h>

extern void MaybeDecrementActorCounterByte0x1D_4(void *actor);

/**
 * @note Address: 0x8002B998
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeDecrementActorCounterByte0x1D_4 (game/ActorCounterByte0x1D_4.c,
 * formerly fn_8004E15C) instead. Same per-actor-type dispatch table
 * (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue17(s32 unused, void *ctx) {
    MaybeDecrementActorCounterByte0x1D_4(*(void **) ((u8 *) ctx - 4));
}
