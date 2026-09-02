#include <dolphin/types.h>

extern void fn_8006E2E4(s32 value);

/**
 * @note Address: 0x8002AC9C
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_8006E2E4 instead.
 * Same per-actor-type dispatch table (0x80166F3C), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue8(s32 unused, void *ctx) {
    fn_8006E2E4(*(s32 *) ((u8 *) ctx - 4));
}
