#include <dolphin/types.h>

extern void fn_8005907C(s32 value);

/**
 * @note Address: 0x8002BDA8
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_8005907C instead.
 * Same per-actor-type dispatch table (0x80166F3C), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue24(s32 unused, void *ctx) {
    fn_8005907C(*(s32 *) ((u8 *) ctx - 4));
}
