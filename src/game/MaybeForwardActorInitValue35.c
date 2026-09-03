#include <dolphin/types.h>

extern void Nop_80087868(s32 arg);  /* real body (game/NopActorInitTargetCluster_80087868.c)
                           takes no args and does nothing - this generic wrapper
                           still forwards a value the same way as its
                           unnamed-target siblings */

/**
 * @note Address: 0x8002A760
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to Nop_80087868 instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue35(s32 unused, void *ctx) {
    Nop_80087868(*(s32 *) ((u8 *) ctx - 4));
}
