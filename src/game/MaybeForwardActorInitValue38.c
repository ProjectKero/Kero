#include <dolphin/types.h>

extern void MaybeReleaseActorPoolNode();  /* old-style: real signature (see the function's own
                           file) differs, but this generic wrapper still forwards
                           a value the same way as its unnamed-target siblings */

/**
 * @note Address: 0x8002C250
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to MaybeReleaseActorPoolNode instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue38(s32 unused, void *ctx) {
    MaybeReleaseActorPoolNode(*(s32 *) ((u8 *) ctx - 4));
}
