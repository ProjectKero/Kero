#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_80066E18(s32 value);
extern void MaybeSetConfigStateWord(s32 a, s32 b);
extern void MaybeResetConfigStateByte(s32 value);
extern s32 MaybeGetConfigStateWord0x4(s32 arg);
extern void fn_80066EA8(s32 a, s32 b);

/**
 * @note Address: 0x8002AD5C
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to fn_80066E18 instead.
 * Same per-actor-type dispatch table (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl`
 * callers found.
 */
void MaybeForwardActorInitValue10(s32 unused, void *ctx) {
    fn_80066E18(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002AD80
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
void OpForwardTwoValues20(ActorEventRecord *dest, s32 *list) {
    MaybeSetConfigStateWord(ARG(s32, 2), ARG(s32, 1));
}

/**
 * @note Address: 0x8002ADA8
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `list[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorInitValueHandlers, no direct bl callers. This
 * variant's getter is the already-named MaybeGetConfigStateWord. True
 * 100%. Graduated out of the sweep pile.
 */
void MaybeForwardValueToDestField0x10_8(ActorEventRecord *dest, s32 *list) {
    extern s32 MaybeGetConfigStateWord(s32 arg);

    dest->result = MaybeGetConfigStateWord(list[-1]);
}

/**
 * @note Address: 0x8002ADDC
 * @note Size: 0x24
 *
 * Byte-for-byte identical shape to MaybeForwardActorInitValue
 * (game/ForwardActorInitValue.c), forwarding to MaybeResetConfigStateByte
 * instead - which takes no real argument, so this just discards its
 * own forwarded value. Same per-actor-type dispatch table
 * (g_actorInitValueHandlers (0x80166C58, 508 entries)), no direct `bl` callers found.
 */
void MaybeForwardActorInitValue11(s32 unused, void *ctx) {
    MaybeResetConfigStateByte(*(s32 *) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002AE00
 * @note Size: 0x34
 *
 * Part of the large batch-mined MaybeForwardValueToDestField0x10_N
 * cluster sharing one exact shape: call a 1-arg getter with `list[-1]`,
 * store its return value into dest->result - same "dest+0x10"
 * result-buffer convention as game/GetActorExtraDataField.c. Reached
 * only through g_actorInitValueHandlers, no direct bl callers. This
 * variant's getter is the already-named MaybeGetConfigStateWord0x4.
 * True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardValueToDestField0x10_7(ActorEventRecord *dest, s32 *list) {
    dest->result = MaybeGetConfigStateWord0x4(list[-1]);
}

/**
 * @note Address: 0x8002AE34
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
void OpForwardTwoValues19(ActorEventRecord *dest, s32 *list) {
    fn_80066EA8(ARG(s32, 2), ARG(s32, 1));
}
