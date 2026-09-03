#include <dolphin/types.h>

extern void Thunk_8002F4A4(s32 arg);  /* real signature (see game/
                           ReleasePoolNodeFromActorManager.c) differs, but this
                           generic wrapper still forwards a value the same way
                           as its unnamed-target siblings */

/**
 * @note Address: 0x8002C198
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to Thunk_8002F4A4 instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue37(s32 unused, void *ctx) {
    Thunk_8002F4A4(*(s32 *) ((u8 *) ctx - 4));
}
