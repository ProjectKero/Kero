#include <dolphin/types.h>

extern void fn_80043898(s32 value);

/**
 * @note Address: 0x8002BAF0
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_80043898 instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue20(s32 unused, void *ctx) {
    fn_80043898(*(s32 *) ((u8 *) ctx - 4));
}
