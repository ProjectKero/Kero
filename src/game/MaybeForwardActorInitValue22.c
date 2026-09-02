#include <dolphin/types.h>

extern void fn_8004256C(s32 value);

/**
 * @note Address: 0x8002BC24
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_8004256C instead.
 * Same per-actor-type dispatch table (0x80166F3C), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue22(s32 unused, void *ctx) {
    fn_8004256C(*(s32 *) ((u8 *) ctx - 4));
}
