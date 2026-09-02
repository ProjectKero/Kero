#include <dolphin/types.h>

extern void fn_80036E98(s32 value);

/**
 * @note Address: 0x8002BF08
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_80036E98 instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue27(s32 unused, void *ctx) {
    fn_80036E98(*(s32 *) ((u8 *) ctx - 4));
}
