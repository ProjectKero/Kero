#include <dolphin/types.h>

extern void MaybeResetConfigStateByte(s32 value);

/**
 * @note Address: 0x8002ADDC
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to MaybeResetConfigStateByte
 * instead - which takes no real argument, so this just discards its
 * own forwarded value. Same per-actor-type dispatch table
 * (0x80166F3C), no direct `bl` callers found.
 */
void MaybeForwardActorInitValue11(s32 unused, void *ctx) {
    MaybeResetConfigStateByte(*(s32 *) ((u8 *) ctx - 4));
}
