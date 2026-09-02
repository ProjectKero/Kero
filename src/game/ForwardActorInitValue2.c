#include <dolphin/types.h>

extern void fn_8006FF98(s32 value);

/**
 * @note Address: 0x80026EDC
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_8006FF98 instead.
 * Same per-actor-type dispatch table (0x80166F3C), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue2(s32 unused, void *ctx) {
    fn_8006FF98(*(s32 *) ((u8 *) ctx - 4));
}
