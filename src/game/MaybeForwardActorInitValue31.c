#include <dolphin/types.h>

extern void fn_8008699C(s32 value);

/**
 * @note Address: 0x8002D440
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_8008699C instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue31(s32 unused, void *ctx) {
    fn_8008699C(*(s32 *) ((u8 *) ctx - 4));
}
