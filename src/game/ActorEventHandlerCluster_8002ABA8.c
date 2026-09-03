#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_800CC418(s32 value);
extern void Thunk_800CBC24(s32 a, s32 b);

/**
 * @note Address: 0x8002ABA8
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_800CC418 instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue7(s32 unused, void *ctx) {
    fn_800CC418(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002ABCC
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table) - `list` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues35(ActorEventRecord *dest, s32 *list) {
    Thunk_800CBC24(ARG(s32, 2), ARG(s32, 1));
}
