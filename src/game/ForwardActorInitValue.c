#include <dolphin/types.h>

extern void fn_8006FC38(s32 value);

/**
 * @note Address: 0x80026A0C
 * @note Size: 0x24
 *
 * A tiny forwarding wrapper, same shape as MaybeForwardActorPoolValue
 * (game/ForwardActorPoolValue.c) but without the pool-global argument:
 * forwards `*(ctx-4)` to fn_8006FC38 (still auto-blob passthrough, not
 * independently landed). Real signature takes 2 params - the first
 * (`unused`) is genuinely dead, confirmed via disasm (retail never
 * touches r3, only reads r4). Not called via any direct `bl` in this
 * binary - referenced only through the same large per-actor-type
 * function-pointer table at g_actorInitValueHandlers (0x80166C58, 508 entries) that MaybeForwardActorPoolValue
 * documents; several immediate neighbors (fn_80026EDC/8002731C/
 * 8002A300/8002A3BC, landed alongside this one) are byte-identical in
 * shape, forwarding to different per-type target functions.
 */
void MaybeForwardActorInitValue(s32 unused, void *ctx) {
    fn_8006FC38(*(s32 *) ((u8 *) ctx - 4));
}
