#include <dolphin/types.h>

extern void MaybePlayUISound(s32 value);

/**
 * @note Address: 0x8002B5A0
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to MaybePlayUISound instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue12(s32 unused, void *ctx) {
    MaybePlayUISound(*(s32 *) ((u8 *) ctx - 4));
}
