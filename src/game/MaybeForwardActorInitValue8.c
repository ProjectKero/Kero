#include <dolphin/types.h>

extern void MaybeResetConfigStateByte2(s32 value);

/**
 * @note Address: 0x8002AC9C
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to
 * MaybeResetConfigStateByte2 instead - which takes no real argument,
 * so this just discards its own forwarded value. Same per-actor-type
 * dispatch table (0x80166F3C), no direct `bl` callers found.
 */
void MaybeForwardActorInitValue8(s32 unused, void *ctx) {
    MaybeResetConfigStateByte2(*(s32 *) ((u8 *) ctx - 4));
}
