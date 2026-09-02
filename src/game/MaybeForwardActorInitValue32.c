#include <dolphin/types.h>

extern void fn_8007CABC(s32 value);

/**
 * @note Address: 0x8002D4C4
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_8007CABC instead.
 * Same per-actor-type dispatch table (0x80166F3C), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue32(s32 unused, void *ctx) {
    fn_8007CABC(*(s32 *) ((u8 *) ctx - 4));
}
