#include <dolphin/types.h>

extern void Thunk_800CBDB4(s32 arg);  /* real body (game/sweep/sweep_800CBD38.c) takes
                           no args - this generic wrapper still forwards a value
                           the same way as its unnamed-target siblings */

/**
 * @note Address: 0x8002B5C4
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to Thunk_800CBDB4 instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue36(s32 unused, void *ctx) {
    Thunk_800CBDB4(*(s32 *) ((u8 *) ctx - 4));
}
