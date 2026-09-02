#include <dolphin/types.h>

extern void fn_8008786C(s32 value);

/**
 * @note Address: 0x8002A784
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_8008786C instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue6(s32 unused, void *ctx) {
    fn_8008786C(*(s32 *) ((u8 *) ctx - 4));
}
